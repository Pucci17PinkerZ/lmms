/*
 * StepEdit.h - FL channel commands on steps: copy, cut, paste, rotate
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

#ifndef LMMS_GUI_STEP_EDIT_H
#define LMMS_GUI_STEP_EDIT_H

#include <QList>

#include "lmms_export.h"

namespace lmms
{
class MidiClip;
class Track;
}

namespace lmms::gui::StepEdit
{

//! FL Channel Rack, Ctrl+C / Ctrl+X / Ctrl+V: the steps (and notes) of the current
//! pattern for each channel, in channel order. Pasting onto fewer or more channels
//! uses the copies in turn.
LMMS_EXPORT void copy(const QList<Track*>& tracks);
LMMS_EXPORT void cut(const QList<Track*>& tracks);
LMMS_EXPORT void paste(const QList<Track*>& tracks);
LMMS_EXPORT bool hasCopy();

//! Shift+Ctrl+Left / Right: move every step one step left (-1) or right (+1),
//! the last one coming back at the start
LMMS_EXPORT void rotate(const QList<Track*>& tracks, int direction);

//! Channel menu "Rotate left / right": the piano roll notes move one step, wrapping
//! around the clip; step notes stay (FL manual)
LMMS_EXPORT void rotateNotes(const QList<Track*>& tracks, int direction);

//! The clip of the current pattern for an instrument track, nullptr otherwise
LMMS_EXPORT MidiClip* currentClip(Track* track);

} // namespace lmms::gui::StepEdit

#endif // LMMS_GUI_STEP_EDIT_H
