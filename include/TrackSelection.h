/*
 * TrackSelection.h - selected tracks of the pattern editor (FL channel LEDs)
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


#ifndef LMMS_GUI_TRACK_SELECTION_H
#define LMMS_GUI_TRACK_SELECTION_H

#include <QList>
#include <QObject>
#include <QPointer>

namespace lmms
{
class Track;
}

namespace lmms::gui
{

class PatternEditor;

//! Like the FL channel selector LEDs: Ctrl+click a track name in the pattern
//! editor to select it, Shift+click for a range. Group actions use it.
class TrackSelection : public QObject
{
	Q_OBJECT
public:
	static TrackSelection* inst();

	bool isSelected(const Track* track) const;
	void toggle(Track* track);
	//! Select every visible track between the last clicked one and `track`
	void selectRange(Track* track, PatternEditor* editor);
	void clear();
	void selectAll(PatternEditor* editor);

	//! Selected tracks still alive, in pattern editor order
	QList<Track*> tracks(PatternEditor* editor) const;

signals:
	void changed();

private:
	TrackSelection() = default;
	QList<QPointer<Track>> m_tracks;
	QPointer<Track> m_last;
};

} // namespace lmms::gui

#endif // LMMS_GUI_TRACK_SELECTION_H
