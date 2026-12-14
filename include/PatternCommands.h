/*
 * PatternCommands.h - the FL Patterns menu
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

#ifndef LMMS_GUI_PATTERN_COMMANDS_H
#define LMMS_GUI_PATTERN_COMMANDS_H

class QMenu;
class QWidget;

namespace lmms::gui::PatternCommands
{

//! No note (and no automation point) in any channel for this pattern
bool isEmpty(int pattern);
//! FL Shift+F4 / F4: the first empty pattern, or the next one after the current pattern;
//! a new one when there is none. `askName` opens the name and color window (FL F4).
void findEmpty(bool fromStart, bool askName, QWidget* parent);
//! FL Shift+Ctrl+Insert: a new empty pattern right before the current one
void insertOne();
//! FL Shift+Ctrl+Up / Down: the current pattern trades places with its neighbour
void moveCurrent(bool up);
//! Asks first, then deletes the current pattern (its playlist track too)
void removeCurrent(QWidget* parent);
void randomColor();
//! Asks how many semitones, then moves every note of the current pattern
void transpose(QWidget* parent);
//! Selects every clip of the current pattern in the playlist
void selectInPlaylist();
//! One new pattern per channel that plays in the current pattern
void splitByChannel();

//! The FL Patterns menu (menu bar), rebuilt each time it opens
void fillMenu(QMenu* menu, QWidget* parent);

} // namespace lmms::gui::PatternCommands

#endif // LMMS_GUI_PATTERN_COMMANDS_H
