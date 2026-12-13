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

#include "Engine.h"
#include "HintBar.h"
#include "Note.h"
#include "Song.h"

namespace lmms::gui
{

namespace
{
constexpr int Margin = 4; //!< keeps the top and bottom values easy to reach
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


QPoint GraphBars::barPoint(int index, float value) const
{
	return {column(index).first + column(index).second / 2, yOf(value)};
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
		p.fillRect(0, yOf(stepBaseValue(m_property)), width(), 1, m_guideColor);
	}
	else if (m_property == StepProperty::Note)
	{
		QColor octave = m_guideColor;
		octave.setAlpha(70);
		for (int key = 12; key < NumKeys; key += 12) { p.fillRect(0, yOf(key), width(), 1, octave); }
	}

	const int base = yOf(stepBaseValue(m_property));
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
		const int capY = v >= stepBaseValue(m_property) ? top : bottom - 1;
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
	if (!m_clip || column < 0 || m_gesture.active()) { return; }
	using Kind = GraphGesture::Kind;
	const float value = valueAt(event->pos().y());
	if (event->button() == Qt::LeftButton && (event->modifiers() & Qt::AltModifier)) { begin(Kind::Reset, column, value); }
	else if (event->button() == Qt::LeftButton && (event->modifiers() & Qt::ControlModifier)) { begin(Kind::Scale, column, value); }
	else if (event->button() == Qt::LeftButton) { begin(Kind::Draw, column, value); }
	else if (event->button() == Qt::RightButton) { begin(Kind::Ramp, column, value); }
	event->accept();
}


void GraphBars::mouseMoveEvent(QMouseEvent* event)
{
	if (!m_gesture.active())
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
	if (!m_clip || column < 0 || m_gesture.active() || event->angleDelta().y() == 0
		|| !stepValue(m_clip, column, m_property, v))
	{
		event->ignore();
		return;
	}
	const int direction = (event->angleDelta().y() > 0 ? 1 : -1) * (event->inverted() ? -1 : 1);
	m_clip->addJournalCheckPoint();
	setStepValue(m_clip, column, m_property, v + direction * stepWheelIncrement(m_property));
	notifyChanged();
	describe(column);
	event->accept();
}


void GraphBars::begin(GraphGesture::Kind kind, int column, float value)
{
	if (!m_gesture.begin(m_clip, m_property, m_columns.size(), kind, column, value)) { return; }
	if (kind == GraphGesture::Kind::Ramp) { m_rampLine = QLine(barPoint(column, value), barPoint(column, value)); }
	notifyChanged();
	describe(column);
}


void GraphBars::drag(int column, float value)
{
	if (column < 0 || !m_gesture.active()) { return; }
	m_gesture.drag(column, value);
	if (m_gesture.kind() == GraphGesture::Kind::Ramp) { m_rampLine.setP2(barPoint(column, value)); }
	notifyChanged();
	describe(column);
}


void GraphBars::finish()
{
	if (!m_gesture.active()) { return; }
	m_gesture.finish();
	m_rampLine = QLine();
	update();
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
