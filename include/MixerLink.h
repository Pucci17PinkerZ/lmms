/*
 * MixerLink.h - instrument color and name follow to its mixer channel (FL track mode)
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


#ifndef LMMS_GUI_MIXER_LINK_H
#define LMMS_GUI_MIXER_LINK_H

#include <QObject>

namespace lmms
{
class InstrumentTrack;
class Track;
class TrackContainer;
}

namespace lmms::gui
{

//! FL "ripple" between a channel and its mixer track: when an instrument's
//! color or name changes, its mixer channel (not the master) gets the same
//! color; the name too while the channel still has its default name.
//! On by default, Settings > Layout can turn it off (ui/linkmixer).
class MixerLink : public QObject
{
	Q_OBJECT
public:
	static MixerLink* inst();

	static bool enabled();
	static void setEnabled(bool on);

	//! Watch the tracks of `container` (song, pattern store)
	void watch(TrackContainer* container);

private:
	MixerLink() = default;
	void watchTrack(Track* track);
	void sync(InstrumentTrack* track, const QString& oldName);
};

} // namespace lmms::gui

#endif // LMMS_GUI_MIXER_LINK_H
