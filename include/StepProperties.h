/*
 * StepProperties.h - per-step values edited by the graph editor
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

#ifndef LMMS_GUI_STEP_PROPERTIES_H
#define LMMS_GUI_STEP_PROPERTIES_H

#include <QString>

#include "lmms_export.h"

namespace lmms
{
class MidiClip;
}

namespace lmms::gui
{

//! What the graph editor edits on each step (FL Channel Rack > Graph Editor).
//! FL also has Release, Mod X, Mod Y and Rep: LMMS notes do not store them.
enum class StepProperty
{
	Note,      //!< key (pitch), 0..127, A4 by default like a new step
	Velocity,  //!< note volume, 0..200 %, 100 by default
	Pan,       //!< note panning, -100 (left)..100 (right)
	FinePitch, //!< detuning in cents, -100..100
	Shift      //!< start delay inside the step, 0..100 % (100 % = 99 % of a step, as in FL)
};

constexpr int StepPropertyCount = 5;

struct StepPropertyInfo
{
	const char* name;  //!< tab text (translated in the GraphEditor context)
	const char* hint;  //!< one-line help for the hint bar
	float min;
	float max;
	float def;         //!< value set by Alt+click
	float wheelStep;   //!< mouse wheel / smallest useful change
	bool bipolar;      //!< bars start from the middle line (pan, fine pitch)
	bool scaleByRatio; //!< Ctrl+drag: true = scale all values, false = move all by the same amount
};

LMMS_EXPORT const StepPropertyInfo& stepPropertyInfo(StepProperty property);

//! Value of the step note at `step`; false if the step is off (no note)
LMMS_EXPORT bool stepValue(MidiClip* clip, int step, StepProperty property, float& value);

//! Change the step note at `step` (nothing if the step is off). The value is
//! clamped to the property range. No journal checkpoint: the caller adds one per gesture.
LMMS_EXPORT void setStepValue(MidiClip* clip, int step, StepProperty property, float value);

//! Text of a value for the hint bar, e.g. "C#5", "78 %", "25 % left", "+12 cents"
LMMS_EXPORT QString stepValueText(StepProperty property, float value);

//! Smallest change that does something (mouse wheel): 1 unit, or 1 tick for Shift
LMMS_EXPORT float stepWheelIncrement(StepProperty property);

//! Where the bars start: the middle line for pan and fine pitch, the minimum otherwise
LMMS_EXPORT float stepBaseValue(StepProperty property);

} // namespace lmms::gui

#endif // LMMS_GUI_STEP_PROPERTIES_H
