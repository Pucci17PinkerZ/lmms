/*
 * ChannelGroups.cpp - FL channel groups: show only one group in the pattern editor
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


#include "ChannelGroups.h"

#include <QTimer>

#include "PatternEditor.h"
#include "Track.h"
#include "TrackView.h"

namespace lmms::gui
{

ChannelGroups* ChannelGroups::inst()
{
	static ChannelGroups s_inst;
	return &s_inst;
}


void ChannelGroups::setEditor(PatternEditor* editor)
{
	m_editor = editor;
	// Tracks added or moved: filter the new views too (realignTracks() keeps the hidden ones hidden)
	connect(editor, &TrackContainerView::tracksRealigned, this, [this]() {
		QTimer::singleShot(0, this, &ChannelGroups::apply);
	});
}


QStringList ChannelGroups::groups() const
{
	QStringList out;
	if (!m_editor) { return out; }
	for (TrackView* view : m_editor->trackViews())
	{
		const QString g = view->getTrack()->channelGroup();
		if (!g.isEmpty() && !out.contains(g)) { out << g; }
	}
	out.sort(Qt::CaseInsensitive);
	return out;
}


void ChannelGroups::setCurrent(const QString& group)
{
	m_current = group;
	apply();
	emit changed();
}


void ChannelGroups::next()
{
	const QStringList all = QStringList{QString()} + groups();
	setCurrent(all.at((all.indexOf(m_current) + 1) % all.size()));
}


void ChannelGroups::previous()
{
	const QStringList all = QStringList{QString()} + groups();
	const int i = all.indexOf(m_current);
	setCurrent(all.at((i - 1 + all.size()) % all.size()));
}


void ChannelGroups::apply()
{
	if (!m_editor) { return; }
	// A group that no track uses any more: back to "all"
	if (!m_current.isEmpty() && !groups().contains(m_current)) { m_current.clear(); emit changed(); }
	for (TrackView* view : m_editor->trackViews())
	{
		const bool shown = m_current.isEmpty() || view->getTrack()->channelGroup() == m_current;
		view->setFilteredOut(!shown);
	}
	// The graph editor hides with its track, and comes back with it
	m_editor->updateTrackFooter();
}

} // namespace lmms::gui
