/*
 * ChannelMenu.h - FL channel button menu for the pattern editor tracks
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

#ifndef LMMS_GUI_CHANNEL_MENU_H
#define LMMS_GUI_CHANNEL_MENU_H

class QPoint;

namespace lmms::gui
{

class TrackLabelButton;
class TrackView;

//! FL Channel Rack: right-click a channel button for its menu. For the
//! instrument tracks of the pattern editor: piano roll, graph editor, rename,
//! fill each 2 / 4 / 8 steps.
namespace ChannelMenu
{

void exec(TrackView* view, TrackLabelButton* label, const QPoint& globalPos);

} // namespace ChannelMenu

} // namespace lmms::gui

#endif // LMMS_GUI_CHANNEL_MENU_H
