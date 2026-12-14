/*
 * StepFill.h - step patterns of the FL advanced fill tool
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

#ifndef LMMS_GUI_STEP_FILL_H
#define LMMS_GUI_STEP_FILL_H

#include <QVector>

#include "lmms_export.h"

namespace lmms
{
class MidiClip;
}

namespace lmms::gui::StepFill
{

//! FL "Fill every": a step every `every` steps, from the first one
LMMS_EXPORT QVector<bool> fillEvery(int every, int length);
//! FL "Euclidean": `pulses` steps spread as evenly as possible (first step on)
LMMS_EXPORT QVector<bool> euclidean(int pulses, int length);
//! FL "Dice": `pulses` steps at random places
LMMS_EXPORT QVector<bool> random(int pulses, int length);
//! The center knob: move every step `by` places (to the right), the end coming back first
LMMS_EXPORT QVector<bool> rotated(const QVector<bool>& steps, int by);

//! The steps of a clip as on / off
LMMS_EXPORT QVector<bool> read(MidiClip* clip);
//! Write a sequence into a clip, repeated to fill it (FL: a shorter sequence loops).
//! Steps that stay on keep their note values; the clip gets enough steps for one sequence.
LMMS_EXPORT void write(MidiClip* clip, const QVector<bool>& sequence);

} // namespace lmms::gui::StepFill

#endif // LMMS_GUI_STEP_FILL_H
