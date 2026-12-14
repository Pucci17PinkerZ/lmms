/*
 * ChannelRackTools.cpp - the FL Channel Rack menu and its tools
 *
 * This file is part of LMMS - https://lmms.io
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this program (see COPYING); if not, write to the
 * Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301 USA.
 *
 */

#include "ChannelRackTools.h"

#include <QCoreApplication>
#include <QInputDialog>
#include <QMenu>
#include <algorithm>

#include "ChannelCommands.h"
#include "Engine.h"
#include "GuiApplication.h"
#include "Instrument.h"
#include "InstrumentTrack.h"
#include "MidiClip.h"
#include "Mixer.h"
#include "MixerView.h"
#include "PatternEditor.h"
#include "PatternRackBar.h"
#include "PatternStore.h"
#include "SampleTrack.h"
#include "Song.h"
#include "TrackSelection.h"
#include "TrackView.h"

namespace lmms::gui::ChannelRackTools
{

namespace
{

QString tr(const char* text)
{
	return QCoreApplication::translate("ChannelRackTools", text);
}

int mixerTrackOf(Track* t)
{
	if (auto it = dynamic_cast<InstrumentTrack*>(t)) { return it->mixerChannelModel()->value(); }
	if (auto st = dynamic_cast<SampleTrack*>(t)) { return st->mixerChannelModel()->value(); }
	return 1 << 20;
}

//! FL: layers, generators, samplers, audio clips, automation (here: no layers)
int typeRank(Track* t)
{
	if (auto it = dynamic_cast<InstrumentTrack*>(t))
	{
		const bool sampler = it->instrument() && QString(it->instrument()->descriptor()->name) == "audiofileprocessor";
		return sampler ? 1 : 0;
	}
	if (t->type() == Track::Type::Sample) { return 2; }
	if (t->type() == Track::Type::Automation) { return 3; }
	return 4;
}

//! Red at the top, violet at the bottom; tracks without a color after them
int hueRank(Track* t)
{
	if (!t->color()) { return 1000; }
	const int hue = t->color()->hsvHue();
	return hue < 0 ? 999 : hue;
}

} // namespace


void selectUnused()
{
	PatternEditor* e = ChannelCommands::editor();
	if (!e) { return; }
	auto sel = TrackSelection::inst();
	sel->clear();
	for (TrackView* view : e->trackViews())
	{
		Track* t = view->getTrack();
		if (t->type() != Track::Type::Instrument || view->isFilteredOut()) { continue; }
		const bool used = std::any_of(t->getClips().begin(), t->getClips().end(), [](Clip* c) {
			auto clip = dynamic_cast<MidiClip*>(c);
			return clip && !clip->notes().empty();
		});
		if (!used) { sel->setSelected(t, true); }
	}
}


void sortBy(SortKey key)
{
	PatternEditor* e = ChannelCommands::editor();
	if (!e) { return; }
	QList<TrackView*> views = e->trackViews();
	std::stable_sort(views.begin(), views.end(), [key](TrackView* a, TrackView* b) {
		Track* ta = a->getTrack();
		Track* tb = b->getTrack();
		switch (key)
		{
			case SortKey::Color: return hueRank(ta) < hueRank(tb);
			case SortKey::Name: return QString::localeAwareCompare(ta->name(), tb->name()) < 0;
			case SortKey::MixerTrack: return mixerTrackOf(ta) < mixerTrackOf(tb);
			case SortKey::Type: return typeRank(ta) < typeRank(tb);
		}
		return false;
	});
	for (int i = 0; i < views.size(); ++i) { e->moveTrackView(views[i], i); }
	Engine::getSong()->setModified();
}


void setMuted(const QList<Track*>& tracks, bool muted)
{
	for (Track* t : tracks) { t->setMuted(muted); }
}


void transpose(const QList<Track*>& tracks, QWidget* parent)
{
	if (tracks.isEmpty()) { return; }
	bool ok = false;
	const int semitones = QInputDialog::getInt(parent, tr("Transpose selected"),
		tr("Semitones (+ up, - down):"), 0, -48, 48, 1, &ok);
	if (!ok || semitones == 0) { return; }
	for (Track* t : tracks)
	{
		auto it = dynamic_cast<InstrumentTrack*>(t);
		if (!it) { continue; }
		// The base note plays the instrument as it is: a lower base note sounds higher
		IntModel* base = it->baseNoteModel();
		base->setValue(std::clamp(base->value() - semitones, 0, NumKeys - 1));
	}
	Engine::getSong()->setModified();
}


void assignFreeMixerTracks(const QList<Track*>& tracks)
{
	Mixer* mixer = Engine::mixer();
	int from = 1;
	for (Track* t : tracks)
	{
		auto it = dynamic_cast<InstrumentTrack*>(t);
		if (!it) { continue; }
		int target = -1;
		for (int i = from; i < static_cast<int>(mixer->numChannels()) && target < 0; ++i)
		{
			if (!mixer->isChannelInUse(i)) { target = i; }
		}
		if (target < 0 && getGUI()->mixerView()) { target = getGUI()->mixerView()->addNewChannel(); }
		if (target < 0) { continue; }
		it->mixerChannelModel()->setValue(target);
		from = target + 1;
	}
	Engine::getSong()->setModified();
}


void fillMenu(QMenu* menu, QWidget* parent)
{
	menu->clear();
	const QList<Track*> targets = ChannelCommands::targets();
	const bool any = !targets.isEmpty();
	auto add = [menu, any](const QString& text, auto fn, bool needsTargets = true) {
		QAction* a = menu->addAction(text, fn);
		a->setEnabled(any || !needsTargets);
		return a;
	};

	QMenu* addOne = menu->addMenu(tr("Add one"));
	PatternRackBar::fillInstrumentMenu(addOne, Engine::patternStore());
	menu->addSeparator();
	add(tr("Select unused channels"), []() { selectUnused(); }, false);
	add(tr("Clone selected"), []() { ChannelCommands::clone(ChannelCommands::targets()); });
	add(tr("Delete selected") + "\tAlt+Del", [parent]() { ChannelCommands::remove(ChannelCommands::targets(), parent); });
	add(tr("Move selected up") + "\tAlt+Up", []() { ChannelCommands::move(ChannelCommands::targets(), true); });
	add(tr("Move selected down") + "\tAlt+Down", []() { ChannelCommands::move(ChannelCommands::targets(), false); });

	QMenu* sort = menu->addMenu(tr("Sort by"));
	sort->addAction(tr("Color"), []() { sortBy(SortKey::Color); });
	sort->addAction(tr("Name"), []() { sortBy(SortKey::Name); });
	sort->addAction(tr("Mixer track number"), []() { sortBy(SortKey::MixerTrack); });
	sort->addAction(tr("Type"), []() { sortBy(SortKey::Type); });

	add(tr("Group selected...") + "\tAlt+G", [parent]() { ChannelCommands::group(ChannelCommands::targets(), parent); });
	QMenu* color = menu->addMenu(tr("Color selected"));
	color->setEnabled(any);
	color->addAction(tr("Gradient"), []() { ChannelCommands::color(ChannelCommands::targets(), true); });
	color->addAction(tr("Random"), []() { ChannelCommands::color(ChannelCommands::targets(), false); });
	menu->addSeparator();
	add(tr("Mute selected"), []() { setMuted(ChannelCommands::targets(), true); });
	add(tr("Unmute selected"), []() { setMuted(ChannelCommands::targets(), false); });
	add(tr("Transpose selected..."), [parent]() { transpose(ChannelCommands::targets(), parent); });
	add(tr("Assign selected to free mixer tracks") + "\tCtrl+L",
		[]() { assignFreeMixerTracks(ChannelCommands::targets()); });
}

} // namespace lmms::gui::ChannelRackTools
