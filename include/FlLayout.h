/*
 * FlLayout.h - arrange the editor windows like FL Studio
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

#ifndef LMMS_GUI_FL_LAYOUT_H
#define LMMS_GUI_FL_LAYOUT_H

#include <QRect>
#include <QSize>

class QMdiArea;

namespace lmms::gui
{

//! Where each window goes in the FL layout, for a workspace of a given size.
struct FlLayoutRects
{
	QRect patternEditor; //!< left column (the "channel rack")
	QRect songEditor;    //!< center, big (the "playlist")
	QRect mixer;         //!< bottom, full width
};

//! Compute the FL layout for a workspace of size `area`. Pure math, no widgets.
//! `patternWidth` is the width the pattern editor needs to show its 16 steps.
//! If there is room, it sits in a left column; otherwise it floats over the
//! playlist (top-left), like the FL channel rack.
//! `mixerHeight` is the height the mixer needs to show its faders entirely.
FlLayoutRects computeFlLayout(const QSize& area, int patternWidth, int mixerHeight);

//! Move/resize the editor windows inside `workspace` to the FL layout.
//! Shows song editor, pattern editor and mixer; hides the controller rack.
//! Piano roll and automation editor keep their visibility but will open
//! over the playlist area.
void applyFlLayout(QMdiArea* workspace);

} // namespace lmms::gui

#endif // LMMS_GUI_FL_LAYOUT_H
