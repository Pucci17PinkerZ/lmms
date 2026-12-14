/*
 * ChannelMenu.cpp - FL channel button menu for the pattern editor tracks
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

#include "ChannelMenu.h"

#include <QCoreApplication>
#include <QMenu>
#include <QPointer>
#include <QTimer>

#include "AdvancedFillDialog.h"
#include "ChannelCommands.h"
#include "InstrumentTrack.h"
#include "PatternRackBar.h"
#include "StepEdit.h"
#include "Engine.h"
#include "GraphEditor.h"
#include "GuiApplication.h"
#include "MainWindow.h"
#include "MidiClip.h"
#include "PatternEditor.h"
#include "PatternStore.h"
#include "PianoRoll.h"
#include "ShortcutManager.h"
#include "Song.h"
#include "Track.h"
#include "TrackLabelButton.h"
#include "TrackView.h"
#include "embed.h"

namespace lmms::gui::ChannelMenu
{

namespace
{

QString tr(const char* text)
{
	return QCoreApplication::translate("ChannelMenu", text);
}

void openInPianoRoll(MidiClip* clip)
{
	auto pianoRoll = getGUI()->pianoRoll();
	pianoRoll->setCurrentMidiClip(clip);
	MainWindow::showEditorWindow(pianoRoll);
	pianoRoll->show();
	pianoRoll->setFocus();
}

//! Insert: the new channel goes right above `target` (FL "Insert a new Channel before")
void moveAbove(Track* added, Track* target)
{
	PatternEditor* e = ChannelCommands::editor();
	if (!e || !added || !target) { return; }
	TrackView* addedView = nullptr;
	int targetIndex = -1;
	const auto& views = e->trackViews();
	for (int i = 0; i < views.size(); ++i)
	{
		if (views[i]->getTrack() == added) { addedView = views[i]; }
		if (views[i]->getTrack() == target) { targetIndex = i; }
	}
	if (addedView && targetIndex >= 0) { e->moveTrackView(addedView, targetIndex); }
}

//! FL "Fill each N steps": one step out of `every`, the others off
void fillEach(MidiClip* clip, int every)
{
	clip->addJournalCheckPoint();
	for (int step = 0; step < clip->steps(); ++step)
	{
		clip->setStep(step, step % every == 0);
	}
	clip->updatePatternTrack();
	Engine::getSong()->setModified();
}

} // namespace


void exec(TrackView* view, TrackLabelButton* label, const QPoint& globalPos)
{
	Track* track = view->getTrack();
	MidiClip* clip = StepEdit::currentClip(track);
	GraphEditor* graphEditor = getGUI()->patternEditor()->graphEditor();
	const QPointer<Track> guard(track);
	// Commands that may delete or rebuild this track run after the click is over
	const auto later = [guard](auto fn) {
		QTimer::singleShot(0, getGUI()->patternEditor(), [guard, fn]() { if (guard) { fn(guard.data()); } });
	};

	QMenu menu(label);
	menu.setObjectName("channelMenu");
	menu.addAction(embed::getIconPixmap("piano"), tr("Piano roll"), [clip]() { openInPianoRoll(clip); })
		->setEnabled(clip != nullptr);
	// The text after the tab is the shortcut column of the menu
	menu.addAction(embed::getIconPixmap("graph_editor"),
		tr("Graph editor") + '\t' + ShortcutManager::inst()->keysText("pattern.graphEditor"),
		[graphEditor, track]() { graphEditor->toggleFor(track); });
	menu.addAction(embed::getIconPixmap("edit_rename"), tr("Rename"), [label]() { label->rename(); });
	menu.addSeparator();

	PatternStore* ps = Engine::patternStore();
	QMenu* insert = menu.addMenu(tr("Insert"));
	PatternRackBar::fillInstrumentMenu(insert, ps, [ps, guard](const QString& plugin) {
		InstrumentTrack* added = PatternRackBar::addInstrument(ps, plugin);
		// Its view comes a moment later: then move it right above the clicked channel
		QTimer::singleShot(0, getGUI()->patternEditor(), [guard, added]() { moveAbove(added, guard); });
	});
	if (dynamic_cast<InstrumentTrack*>(track))
	{
		QMenu* replace = menu.addMenu(tr("Replace"));
		PatternRackBar::fillInstrumentMenu(replace, ps, [later](const QString& plugin) {
			later([plugin](Track* t) {
				static_cast<InstrumentTrack*>(t)->loadInstrument(plugin);
				Engine::getSong()->setModified();
			});
		});
	}
	menu.addAction(tr("Clone"), [track]() { ChannelCommands::clone({track}); });
	menu.addAction(tr("Delete"), [later]() { later([](Track* t) { ChannelCommands::remove({t}, nullptr); }); });
	menu.addSeparator();
	menu.addAction(tr("Cut") + "\tCtrl+X", [track]() { StepEdit::cut({track}); });
	menu.addAction(tr("Copy") + "\tCtrl+C", [track]() { StepEdit::copy({track}); });
	menu.addAction(tr("Paste") + "\tCtrl+V", [track]() { StepEdit::paste({track}); })->setEnabled(StepEdit::hasCopy());
	menu.addSeparator();
	for (const int every : {2, 4, 8})
	{
		menu.addAction(tr("Fill each %1 steps").arg(every), [clip, every]() { fillEach(clip, every); })
			->setEnabled(clip != nullptr);
	}
	menu.addAction(tr("Advanced fill..."), [later]() {
		later([](Track* t) { AdvancedFillDialog::open(t, getGUI()->mainWindow()); });
	})->setEnabled(clip != nullptr);
	menu.addAction(tr("Rotate left") + "\tShift+Ctrl+Left", [track]() { StepEdit::rotateNotes({track}, -1); });
	menu.addAction(tr("Rotate right") + "\tShift+Ctrl+Right", [track]() { StepEdit::rotateNotes({track}, 1); });

	menu.exec(globalPos);
}

} // namespace lmms::gui::ChannelMenu
