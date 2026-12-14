/*
 * StepPainter.h - FL step sequencer mouse gestures on a pattern editor clip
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

#ifndef LMMS_GUI_STEP_PAINTER_H
#define LMMS_GUI_STEP_PAINTER_H

#include <Qt>
#include <QPointer>

#include "MidiClip.h"

namespace lmms::gui
{

//! FL manual, Channel Rack > Stepsequencer: "Left-click step buttons to activate a
//! step; Right-Click to deactivate a step", and dragging does the same on every step
//! the mouse passes over. One undo step per gesture. With the setting "use both
//! mouse buttons" off, the LMMS behaviour comes back (left click toggles).
class StepPainter
{
public:
	static bool bothButtons();
	static void setBothButtons(bool on);

	//! Start a gesture on `step`. False: this button does nothing here (LMMS handles it)
	bool press(MidiClip* clip, int step, Qt::MouseButton button);
	//! The mouse is over `step` now; the steps in between are done too
	void moveTo(int step);
	void release();
	bool active() const { return m_active; }

private:
	void set(int step);

	QPointer<MidiClip> m_clip;
	bool m_active = false;
	bool m_turnOn = true;
	int m_lastStep = -1;
};

} // namespace lmms::gui

#endif // LMMS_GUI_STEP_PAINTER_H
