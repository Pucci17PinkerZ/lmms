/*
 * ChannelCommands.h - FL channel rack commands on pattern editor tracks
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

#ifndef LMMS_GUI_CHANNEL_COMMANDS_H
#define LMMS_GUI_CHANNEL_COMMANDS_H

#include <QList>

class QWidget;

namespace lmms
{
class Track;
}

namespace lmms::gui
{

class PatternEditor;

//! What the FL channel rack does to channels (pattern editor tracks), shared by the
//! Selection menu, the channel menus, the selector LEDs and the keys.
namespace ChannelCommands
{

PatternEditor* editor();
//! The selected channels, or the current one when nothing is selected
QList<Track*> targets();

void clone(const QList<Track*>& tracks);
//! Asks first, then deletes
void remove(const QList<Track*>& tracks, QWidget* parent);
//! One place up or down; a block at the edge keeps its order
void move(const QList<Track*>& tracks, bool up);
void color(const QList<Track*>& tracks, bool gradient);
//! Asks for the group name (new or existing)
void group(const QList<Track*>& tracks, QWidget* parent);

//! Arrows: the channel above / below becomes the selected one (extend: added to the selection)
void selectNeighbour(bool up, bool extend);
//! FL 1..9, 0: mute or unmute the n-th channel on screen (0-based)
void toggleMute(int index);

} // namespace ChannelCommands

} // namespace lmms::gui

#endif // LMMS_GUI_CHANNEL_COMMANDS_H
