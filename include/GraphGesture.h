/*
 * GraphGesture.h - the graph editor gestures on the steps of a clip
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

#ifndef LMMS_GUI_GRAPH_GESTURE_H
#define LMMS_GUI_GRAPH_GESTURE_H

#include <QPointer>
#include <QVector>

#include "MidiClip.h"
#include "StepProperties.h"

namespace lmms::gui
{

//! What a mouse gesture does to the step values, without any drawing
//! (FL manual, Channel Rack > Graph Editor):
//! Draw  = set the bars the mouse passes over,
//! Reset = put them back to the default (Alt),
//! Scale = the other bars follow the one held (Ctrl),
//! Ramp  = the bars between two points follow a straight line (right button).
//! Values are read and written through StepProperties.
class LMMS_EXPORT GraphGesture
{
public:
	enum class Kind { None, Draw, Scale, Ramp, Reset };

	//! Start at `column` with one undo step for the whole gesture.
	//! False (and nothing done) when Scale starts on a step that is off.
	bool begin(MidiClip* clip, StepProperty property, int columnCount, Kind kind, int column, float value);
	//! The mouse is now over `column`, at `value`; columns in between are not skipped
	void drag(int column, float value);
	void finish();

	Kind kind() const { return m_kind; }
	bool active() const { return m_kind != Kind::None; }
	int anchorColumn() const { return m_anchorColumn; }
	float anchorValue() const { return m_anchorValue; }

private:
	void apply(int column, float value);
	void restore(int column);
	//! Set the columns from `from` to `to` (both included) along a straight line
	void line(int from, float fromValue, int to, float toValue);

	QPointer<MidiClip> m_clip;
	StepProperty m_property = StepProperty::Velocity;
	Kind m_kind = Kind::None;
	int m_lastColumn = -1;
	float m_lastValue = 0;
	int m_anchorColumn = -1;
	float m_anchorValue = 0;
	QVector<float> m_before; //!< values when the gesture started (NaN = step off)
};

} // namespace lmms::gui

#endif // LMMS_GUI_GRAPH_GESTURE_H
