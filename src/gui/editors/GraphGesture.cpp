/*
 * GraphGesture.cpp - the graph editor gestures on the steps of a clip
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

#include "GraphGesture.h"

#include <cmath>
#include <limits>

namespace lmms::gui
{

bool GraphGesture::begin(MidiClip* clip, StepProperty property, int columnCount, Kind kind, int column, float value)
{
	finish();
	if (!clip || kind == Kind::None || column < 0 || column >= columnCount) { return false; }

	m_before.resize(columnCount);
	for (int i = 0; i < columnCount; ++i)
	{
		float v = 0;
		m_before[i] = stepValue(clip, i, property, v) ? v : std::numeric_limits<float>::quiet_NaN();
	}
	// Ctrl+drag moves the others relative to the bar under the mouse: it needs one
	if (kind == Kind::Scale && std::isnan(m_before[column])) { return false; }

	clip->addJournalCheckPoint(); // one undo step for the whole gesture
	m_clip = clip;
	m_property = property;
	m_kind = kind;
	m_anchorColumn = m_lastColumn = column;
	m_anchorValue = kind == Kind::Scale ? m_before[column] : value;
	m_lastValue = value;
	drag(column, value);
	return true;
}


void GraphGesture::drag(int column, float value)
{
	if (!m_clip || m_kind == Kind::None || column < 0 || column >= m_before.size()) { return; }
	const StepPropertyInfo& info = stepPropertyInfo(m_property);

	switch (m_kind)
	{
		case Kind::Draw:
			line(m_lastColumn, m_lastValue, column, value);
			break;
		case Kind::Reset:
			line(m_lastColumn, info.def, column, info.def);
			break;
		case Kind::Scale:
		{
			// Ratio around the base line (velocity, pan, fine pitch, shift), or the
			// same move for every bar where a ratio means nothing (note pitch)
			const float base = stepBaseValue(m_property);
			const float held = m_anchorValue - base;
			for (int c = 0; c < m_before.size(); ++c)
			{
				if (std::isnan(m_before[c])) { continue; }
				if (info.scaleByRatio && std::abs(held) > 1e-3f)
				{
					apply(c, base + (m_before[c] - base) * (value - base) / held);
				}
				else { apply(c, m_before[c] + (value - m_anchorValue)); }
			}
			break;
		}
		case Kind::Ramp:
			// From the press point to the mouse: undo what the previous move did first
			for (int c = 0; c < m_before.size(); ++c) { restore(c); }
			line(m_anchorColumn, m_anchorValue, column, value);
			break;
		case Kind::None:
			return;
	}
	m_lastColumn = column;
	m_lastValue = value;
}


void GraphGesture::finish()
{
	m_kind = Kind::None;
	m_before.clear();
}


void GraphGesture::line(int from, float fromValue, int to, float toValue)
{
	const int dir = to >= from ? 1 : -1;
	for (int c = from;; c += dir)
	{
		const float t = to == from ? 1.f : static_cast<float>(c - from) / (to - from);
		apply(c, fromValue + (toValue - fromValue) * t);
		if (c == to) { break; }
	}
}


void GraphGesture::apply(int column, float value)
{
	setStepValue(m_clip, column, m_property, value);
}


void GraphGesture::restore(int column)
{
	if (column < m_before.size() && !std::isnan(m_before[column]))
	{
		setStepValue(m_clip, column, m_property, m_before[column]);
	}
}

} // namespace lmms::gui
