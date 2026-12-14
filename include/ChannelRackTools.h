/*
 * ChannelRackTools.h - the FL Channel Rack menu and its tools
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

#ifndef LMMS_GUI_CHANNEL_RACK_TOOLS_H
#define LMMS_GUI_CHANNEL_RACK_TOOLS_H

#include <QList>

class QMenu;
class QWidget;

namespace lmms
{
class Track;
}

namespace lmms::gui::ChannelRackTools
{

//! FL "Sort by": red to violet, A to Z, mixer track number, generators then samplers
enum class SortKey { Color, Name, MixerTrack, Type };

void selectUnused();
void sortBy(SortKey key);
void setMuted(const QList<Track*>& tracks, bool muted);
//! Asks how many semitones (+ up, - down); moves each instrument's base note the other way
void transpose(const QList<Track*>& tracks, QWidget* parent);
//! FL Ctrl+L: each instrument goes to the first mixer track nobody uses (a new one if needed)
void assignFreeMixerTracks(const QList<Track*>& tracks);

//! The FL Channel Rack menu (Channel options), rebuilt each time it opens
void fillMenu(QMenu* menu, QWidget* parent);

} // namespace lmms::gui::ChannelRackTools

#endif // LMMS_GUI_CHANNEL_RACK_TOOLS_H
