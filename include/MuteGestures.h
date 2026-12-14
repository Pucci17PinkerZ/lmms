/*
 * MuteGestures.h - FL gestures on a track's mute button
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

#ifndef LMMS_GUI_MUTE_GESTURES_H
#define LMMS_GUI_MUTE_GESTURES_H

#include <QObject>

namespace lmms
{
class Track;
}

namespace lmms::gui
{

class AutomatableButton;

//! FL manual, Channel Rack > Mute Control (and Playlist track mute): click = mute,
//! Ctrl+click = solo, Alt+click = mute or unmute the track's group, right-click = a
//! menu with Solo first, then the usual automation entries.
class MuteGestures : public QObject
{
	Q_OBJECT
public:
	//! Lives as long as the mute button (its parent)
	MuteGestures(Track* track, AutomatableButton* mute, AutomatableButton* solo);

protected:
	bool eventFilter(QObject* watched, QEvent* event) override;

private:
	void toggleSolo();
	void toggleGroupMute();
	void showMenu();

	Track* m_track;
	AutomatableButton* m_mute;
	AutomatableButton* m_solo;
};

} // namespace lmms::gui

#endif // LMMS_GUI_MUTE_GESTURES_H
