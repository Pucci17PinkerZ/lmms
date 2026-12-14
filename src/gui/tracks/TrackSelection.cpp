/*
 * TrackSelection.cpp - selected tracks of the pattern editor (FL channel LEDs)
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


#include "TrackSelection.h"

#include "PatternEditor.h"
#include "Track.h"
#include "TrackView.h"

namespace lmms::gui
{

TrackSelection* TrackSelection::inst()
{
	static TrackSelection s_inst;
	return &s_inst;
}


bool TrackSelection::isSelected(const Track* track) const
{
	for (const auto& t : m_tracks)
	{
		if (t == track) { return true; }
	}
	return false;
}


void TrackSelection::toggle(Track* track)
{
	if (!track) { return; }
	if (isSelected(track)) { m_tracks.removeAll(QPointer<Track>(track)); }
	else { m_tracks.append(track); }
	m_last = track;
	emit changed();
}


void TrackSelection::setSelected(Track* track, bool selected)
{
	if (!track || isSelected(track) == selected) { return; }
	if (selected) { m_tracks.append(track); }
	else { m_tracks.removeAll(QPointer<Track>(track)); }
	m_last = track;
	emit changed();
}


void TrackSelection::selectOnly(Track* track)
{
	m_tracks.clear();
	if (track) { m_tracks.append(track); }
	m_last = track;
	emit changed();
	setCurrent(track);
}


void TrackSelection::selectRange(Track* track, PatternEditor* editor)
{
	if (!m_last || !editor) { toggle(track); return; }
	bool inside = false;
	for (TrackView* view : editor->trackViews())
	{
		Track* t = view->getTrack();
		const bool edge = (t == track || t == m_last);
		if (edge || inside)
		{
			if (!view->isFilteredOut() && !isSelected(t)) { m_tracks.append(t); }
		}
		if (edge && track != m_last) { inside = !inside; }
	}
	m_last = track;
	emit changed();
}


void TrackSelection::clear()
{
	m_tracks.clear();
	emit changed();
}


void TrackSelection::selectAll(PatternEditor* editor)
{
	m_tracks.clear();
	if (editor)
	{
		for (TrackView* view : editor->trackViews())
		{
			if (!view->isFilteredOut()) { m_tracks.append(view->getTrack()); }
		}
	}
	emit changed();
}


Track* TrackSelection::current() const
{
	return m_current;
}


void TrackSelection::setCurrent(Track* track)
{
	if (m_current == track) { return; }
	m_current = track;
	emit currentChanged();
}


QList<Track*> TrackSelection::targets(PatternEditor* editor) const
{
	QList<Track*> out = tracks(editor);
	if (!out.isEmpty() || !m_current || !editor) { return out; }
	for (TrackView* view : editor->trackViews())
	{
		if (view->getTrack() == m_current) { out.append(m_current); }
	}
	return out;
}


QList<Track*> TrackSelection::tracks(PatternEditor* editor) const
{
	QList<Track*> out;
	if (!editor) { return out; }
	for (TrackView* view : editor->trackViews())
	{
		if (isSelected(view->getTrack())) { out.append(view->getTrack()); }
	}
	return out;
}

} // namespace lmms::gui
