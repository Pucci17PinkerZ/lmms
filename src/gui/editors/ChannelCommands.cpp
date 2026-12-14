/*
 * ChannelCommands.cpp - FL channel rack commands on pattern editor tracks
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

#include "ChannelCommands.h"

#include <QCoreApplication>
#include <QInputDialog>
#include <QMessageBox>
#include <QRandomGenerator>
#include <algorithm>

#include "ChannelGroups.h"
#include "Engine.h"
#include "GuiApplication.h"
#include "PatternColors.h"
#include "PatternEditor.h"
#include "Song.h"
#include "Track.h"
#include "TrackSelection.h"
#include "TrackView.h"

namespace lmms::gui::ChannelCommands
{

namespace
{

QString tr(const char* text)
{
	return QCoreApplication::translate("ChannelCommands", text);
}

TrackView* viewOf(const Track* track)
{
	PatternEditor* e = editor();
	if (!e || !track) { return nullptr; }
	for (TrackView* view : e->trackViews())
	{
		if (view->getTrack() == track) { return view; }
	}
	return nullptr;
}

} // namespace


PatternEditor* editor()
{
	return getGUI() && getGUI()->patternEditor() ? getGUI()->patternEditor()->m_editor : nullptr;
}


QList<Track*> targets()
{
	return TrackSelection::inst()->targets(editor());
}


void clone(const QList<Track*>& tracks)
{
	for (Track* t : tracks) { t->clone(); }
	if (!tracks.isEmpty()) { Engine::getSong()->setModified(); }
}


void remove(const QList<Track*>& tracks, QWidget* parent)
{
	PatternEditor* e = editor();
	if (!e || tracks.isEmpty()) { return; }
	if (QMessageBox::question(parent, tr("Delete tracks"),
		tr("Delete the %1 selected tracks and their notes?").arg(tracks.size())) != QMessageBox::Yes)
	{
		return;
	}
	for (Track* t : tracks)
	{
		if (TrackView* view = viewOf(t)) { e->deleteTrackView(view); }
	}
	TrackSelection::inst()->clear();
	Engine::getSong()->setModified();
}


void move(const QList<Track*>& tracks, bool up)
{
	PatternEditor* e = editor();
	if (!e) { return; }
	// Tracks in screen order, from the side they move towards
	QList<TrackView*> views;
	for (TrackView* view : e->trackViews())
	{
		if (tracks.contains(view->getTrack())) { views.append(view); }
	}
	if (!up) { std::reverse(views.begin(), views.end()); }
	// A selected track stays in place at the edge, and so does every selected track
	// stacked right behind it: the selection keeps its order (FL "Move selected up/down")
	QList<const TrackView*> blocked;
	for (TrackView* view : views)
	{
		const TrackView* neighbour = e->shownNeighbour(view, up);
		if (!neighbour || blocked.contains(neighbour)) { blocked.append(view); continue; }
		if (up) { e->moveTrackViewUp(view); }
		else { e->moveTrackViewDown(view); }
	}
	Engine::getSong()->setModified();
}


void color(const QList<Track*>& tracks, bool gradient)
{
	const int n = tracks.size();
	for (int i = 0; i < n; ++i)
	{
		QColor c;
		if (gradient)
		{
			// From red to violet across the selection (same lightness as the palette)
			const QColor a = patternColor(0), b = patternColor(8);
			const double k = n > 1 ? static_cast<double>(i) / (n - 1) : 0.0;
			c = QColor::fromHsvF(a.hsvHueF() + (b.hsvHueF() - a.hsvHueF()) * k, a.hsvSaturationF(), a.valueF());
		}
		else { c = patternColor(QRandomGenerator::global()->bounded(PatternColorCount)); }
		tracks[i]->addJournalCheckPoint();
		tracks[i]->setColor(c);
	}
	if (n > 0) { Engine::getSong()->setModified(); }
}


void group(const QList<Track*>& tracks, QWidget* parent)
{
	if (tracks.isEmpty()) { return; }
	bool ok = false;
	const QString name = QInputDialog::getItem(parent, tr("Group selected tracks"),
		tr("Group name (new or existing):"), ChannelGroups::inst()->groups(), 0, true, &ok).trimmed();
	if (!ok || name.isEmpty()) { return; }
	for (Track* t : tracks) { t->setChannelGroup(name); }
	Engine::getSong()->setModified();
}


void selectNeighbour(bool up, bool extend)
{
	PatternEditor* e = editor();
	if (!e) { return; }
	auto sel = TrackSelection::inst();
	TrackView* from = viewOf(sel->current());
	TrackView* to = nullptr;
	if (from) { to = e->shownNeighbour(from, up); }
	else
	{
		// Nothing current yet: start at the first (or last) channel on screen
		for (TrackView* view : e->trackViews())
		{
			if (view->isFilteredOut()) { continue; }
			to = view;
			if (!up) { break; }
		}
	}
	if (!to) { return; }
	if (extend)
	{
		if (from) { sel->setSelected(from->getTrack(), true); }
		sel->setSelected(to->getTrack(), true);
	}
	else { sel->selectOnly(to->getTrack()); }
	e->focusTrack(to->getTrack());
	e->scrollToTrackView(to);
}


void toggleMute(int index)
{
	PatternEditor* e = editor();
	if (!e) { return; }
	int i = 0;
	for (TrackView* view : e->trackViews())
	{
		if (view->isFilteredOut()) { continue; }
		if (i++ == index)
		{
			Track* t = view->getTrack();
			t->setMuted(!t->isMuted());
			return;
		}
	}
}

} // namespace lmms::gui::ChannelCommands
