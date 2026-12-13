/*
 * GraphBars.cpp - the bars of the graph editor (one per step)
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

#include "GraphBars.h"

#include <QCoreApplication>
#include <QMouseEvent>
#include <QPainter>
#include <QWheelEvent>
#include <algorithm>
#include <cmath>
#include <limits>

#include "Engine.h"
#include "HintBar.h"
#include "Note.h"
#include "Song.h"

namespace lmms::gui
{

namespace
{
constexpr int Margin = 4; //!< keeps the top and bottom values easy to reach
const float NoStep = std::numeric_limits<float>::quiet_NaN();
}


GraphBars::GraphBars(QWidget* parent) :
	QWidget(parent)
{
	setObjectName("graphBars");
	setMouseTracking(true);
	// The theme sets these (qproperty-*); fallbacks for the LMMS default theme
	m_barColor = palette().color(QPalette::Highlight);
	m_barTopColor = m_barColor.lighter(130);
	m_backgroundDark = palette().color(QPalette::Base).darker(115);
	m_backgroundLight = palette().color(QPalette::Base);
	m_lineColor = palette().color(QPalette::Shadow);
	m_guideColor = palette().color(QPalette::Mid);
}


void GraphBars::setClip(MidiClip* clip)
{
	if (m_clip == clip) { return; }
	finish();
	if (m_clip) { disconnect(m_clip, nullptr, this, nullptr); }
	m_clip = clip;
	if (m_clip) { connect(m_clip, &MidiClip::dataChanged, this, [this]() { update(); }); }
	update();
}


void GraphBars::setStepProperty(StepProperty property)
{
	finish();
	m_property = property;
	update();
	describe(m_hoverColumn);
}


void GraphBars::setColumns(const QVector<QPair<int, int>>& columns)
{
	if (columns == m_columns) { return; }
	finish();
	m_columns = columns;
	update();
}


QPair<int, int> GraphBars::column(int index) const
{
	// Stored in the graph editor's coordinates (= the track row's): this widget's own
	// place in the editor is only known once the layout ran, so it is applied here
	return {m_columns[index].first - x(), m_columns[index].second};
}


QRect GraphBars::graphRect() const
{
	return rect().adjusted(0, Margin, 0, -Margin);
}


int GraphBars::columnAt(int x, bool clampToEdges) const
{
	if (m_columns.isEmpty()) { return -1; }
	const int left = column(0).first;
	const int right = column(m_columns.size() - 1).first + column(m_columns.size() - 1).second;
	if (x < left || x >= right)
	{
		if (!clampToEdges) { return -1; }
		return x < left ? 0 : m_columns.size() - 1;
	}
	for (int i = m_columns.size() - 1; i > 0; --i)
	{
		if (x >= column(i).first) { return i; }
	}
	return 0;
}


float GraphBars::valueAt(int y) const
{
	const StepPropertyInfo& info = stepPropertyInfo(m_property);
	const QRect r = graphRect();
	const float t = 1.f - std::clamp(static_cast<float>(y - r.top()) / std::max(1, r.height() - 1), 0.f, 1.f);
	return info.min + t * (info.max - info.min);
}


int GraphBars::yOf(float value) const
{
	const StepPropertyInfo& info = stepPropertyInfo(m_property);
	const QRect r = graphRect();
	const float t = std::clamp((value - info.min) / (info.max - info.min), 0.f, 1.f);
	return r.top() + static_cast<int>(std::lround((1.f - t) * (r.height() - 1)));
}


float GraphBars::baseValue() const
{
	const StepPropertyInfo& info = stepPropertyInfo(m_property);
	return info.bipolar ? (info.min + info.max) / 2 : info.min;
}


void GraphBars::paintEvent(QPaintEvent*)
{
	QPainter p(this);
	p.fillRect(rect(), m_backgroundDark);
	QColor hover = m_guideColor;
	hover.setAlpha(40);
	for (int i = 0; i < m_columns.size(); ++i)
	{
		const auto [x, w] = column(i);
		// Every other beat is lighter, like the step buttons above
		if ((i / 4) % 2) { p.fillRect(x, 0, w, height(), m_backgroundLight); }
		if (i == m_hoverColumn) { p.fillRect(x, 0, w, height(), hover); }
		if (i > 0 && i % 4 == 0) { p.fillRect(x, 0, 1, height(), m_lineColor); }
	}

	// Reference lines: the middle (pan, fine pitch) or every C (note)
	if (stepPropertyInfo(m_property).bipolar)
	{
		p.fillRect(0, yOf(baseValue()), width(), 1, m_guideColor);
	}
	else if (m_property == StepProperty::Note)
	{
		QColor octave = m_guideColor;
		octave.setAlpha(70);
		for (int key = 12; key < NumKeys; key += 12) { p.fillRect(0, yOf(key), width(), 1, octave); }
	}

	const int base = yOf(baseValue());
	for (int i = 0; m_clip && i < m_columns.size(); ++i)
	{
		float v = 0;
		if (!stepValue(m_clip, i, m_property, v)) { continue; } // step off: no bar
		const auto [x, w] = column(i);
		const int y = yOf(v);
		const int left = x + 1;
		const int barWidth = std::max(1, w - 2);
		const int top = std::min(y, base);
		const int bottom = std::max(y, base);
		p.fillRect(left, top, barWidth, bottom - top + 1, m_barColor);
		// The value end of the bar is brighter (also marks a value at the minimum)
		const int capY = v >= baseValue() ? top : bottom - 1;
		p.fillRect(left, capY, barWidth, 2, m_barTopColor);
	}

	if (!m_rampLine.isNull())
	{
		p.setRenderHint(QPainter::Antialiasing);
		p.setPen(QPen(m_barTopColor, 1, Qt::DashLine));
		p.drawLine(m_rampLine);
	}
}


void GraphBars::mousePressEvent(QMouseEvent* event)
{
	const int column = columnAt(event->pos().x(), false);
	if (!m_clip || column < 0 || m_gesture != Gesture::None) { return; }
	const float value = valueAt(event->pos().y());
	if (event->button() == Qt::LeftButton && (event->modifiers() & Qt::AltModifier)) { begin(Gesture::Reset, column, value); }
	else if (event->button() == Qt::LeftButton && (event->modifiers() & Qt::ControlModifier)) { begin(Gesture::Scale, column, value); }
	else if (event->button() == Qt::LeftButton) { begin(Gesture::Draw, column, value); }
	else if (event->button() == Qt::RightButton) { begin(Gesture::Ramp, column, value); }
	event->accept();
}


void GraphBars::mouseMoveEvent(QMouseEvent* event)
{
	if (m_gesture == Gesture::None)
	{
		const int column = columnAt(event->pos().x(), false);
		if (column != m_hoverColumn)
		{
			m_hoverColumn = column;
			update();
		}
		describe(column);
		return;
	}
	drag(columnAt(event->pos().x(), true), valueAt(event->pos().y()));
}


void GraphBars::mouseReleaseEvent(QMouseEvent*)
{
	finish();
}


void GraphBars::leaveEvent(QEvent*)
{
	m_hoverColumn = -1;
	update();
}


void GraphBars::wheelEvent(QWheelEvent* event)
{
	const int column = columnAt(event->position().toPoint().x(), false);
	float v = 0;
	if (!m_clip || column < 0 || m_gesture != Gesture::None || event->angleDelta().y() == 0
		|| !stepValue(m_clip, column, m_property, v))
	{
		event->ignore();
		return;
	}
	const int direction = (event->angleDelta().y() > 0 ? 1 : -1) * (event->inverted() ? -1 : 1);
	m_clip->addJournalCheckPoint();
	apply(column, v + direction * stepWheelIncrement(m_property));
	notifyChanged();
	describe(column);
	event->accept();
}


void GraphBars::begin(Gesture gesture, int column, float value)
{
	m_before.resize(m_columns.size());
	for (int i = 0; i < m_columns.size(); ++i)
	{
		float v = 0;
		m_before[i] = stepValue(m_clip, i, m_property, v) ? v : NoStep;
	}
	// Ctrl+drag moves the others relative to the bar under the mouse: it needs one
	if (gesture == Gesture::Scale && std::isnan(m_before[column])) { return; }

	m_clip->addJournalCheckPoint(); // one undo step for the whole gesture
	m_gesture = gesture;
	m_anchorColumn = m_lastColumn = column;
	m_anchorValue = gesture == Gesture::Scale ? m_before[column] : value;
	m_lastValue = value;
	if (gesture == Gesture::Ramp)
	{
		const QPoint start(this->column(column).first + this->column(column).second / 2, yOf(value));
		m_rampLine = QLine(start, start);
	}
	drag(column, value);
}


void GraphBars::drag(int column, float value)
{
	if (column < 0 || !m_clip) { return; }
	const StepPropertyInfo& info = stepPropertyInfo(m_property);
	// Linear steps from one column to another, both included (fast moves skip no column)
	const auto line = [](int from, float fromValue, int to, float toValue, auto set) {
		const int dir = to >= from ? 1 : -1;
		for (int c = from;; c += dir)
		{
			const float t = to == from ? 1.f : static_cast<float>(c - from) / (to - from);
			set(c, fromValue + (toValue - fromValue) * t);
			if (c == to) { break; }
		}
	};
	const auto set = [this](int c, float v) { apply(c, v); };

	switch (m_gesture)
	{
		case Gesture::Draw:
			line(m_lastColumn, m_lastValue, column, value, set);
			break;
		case Gesture::Reset:
			line(m_lastColumn, info.def, column, info.def, set);
			break;
		case Gesture::Scale:
		{
			const float center = baseValue();
			const float held = m_anchorValue - center;
			for (int c = 0; c < m_before.size(); ++c)
			{
				if (std::isnan(m_before[c])) { continue; }
				if (info.scaleByRatio && std::abs(held) > 1e-3f)
				{
					apply(c, center + (m_before[c] - center) * (value - center) / held);
				}
				else { apply(c, m_before[c] + (value - m_anchorValue)); }
			}
			break;
		}
		case Gesture::Ramp:
			for (int c = 0; c < m_before.size(); ++c) { restoreColumn(c); }
			line(m_anchorColumn, m_anchorValue, column, value, set);
			m_rampLine.setP2(QPoint(this->column(column).first + this->column(column).second / 2, yOf(value)));
			break;
		case Gesture::None:
			return;
	}
	m_lastColumn = column;
	m_lastValue = value;
	notifyChanged();
	describe(column);
}


void GraphBars::finish()
{
	if (m_gesture == Gesture::None) { return; }
	m_gesture = Gesture::None;
	m_rampLine = QLine();
	m_before.clear();
	update();
}


void GraphBars::apply(int column, float value)
{
	setStepValue(m_clip, column, m_property, value);
}


void GraphBars::restoreColumn(int column)
{
	if (column < m_before.size() && !std::isnan(m_before[column]))
	{
		setStepValue(m_clip, column, m_property, m_before[column]);
	}
}


void GraphBars::notifyChanged()
{
	if (!m_clip) { return; }
	emit m_clip->dataChanged();     // step buttons (velocity shade) and this widget
	m_clip->updatePatternTrack();   // playlist pattern clip, piano roll
	Engine::getSong()->setModified();
}


void GraphBars::describe(int column)
{
	const StepPropertyInfo& info = stepPropertyInfo(m_property);
	const QString title = tr("Graph editor: %1").arg(QCoreApplication::translate("GraphEditor", info.name));
	QString value;
	float v = 0;
	if (column < 0) { value = QCoreApplication::translate("GraphEditor", info.hint); }
	else if (m_clip && stepValue(m_clip, column, m_property, v))
	{
		value = tr("Step %1: %2").arg(column + 1).arg(stepValueText(m_property, v));
	}
	else { value = tr("Step %1: off").arg(column + 1); }
	HintBar::describe(this, title, value, tr("Drag: set | Ctrl: all | Right-drag: ramp | Alt: reset"));
}

} // namespace lmms::gui
