/*
 * GraphBars.h - the bars of the graph editor (one per step)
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

#ifndef LMMS_GUI_GRAPH_BARS_H
#define LMMS_GUI_GRAPH_BARS_H

#include <QLine>
#include <QPair>
#include <QPointer>
#include <QVector>
#include <QWidget>

#include "GraphGesture.h"
#include "MidiClip.h"
#include "StepProperties.h"

namespace lmms::gui
{

//! One bar per step of a pattern, for the property chosen in the graph editor.
//! Gestures from the FL manual (Channel Rack > Graph Editor): drag = set,
//! Ctrl+drag = the other bars follow, right-drag = ramp, Alt+click/drag = reset.
//! The wheel nudges one bar by the smallest step.
class GraphBars : public QWidget
{
	Q_OBJECT
	Q_PROPERTY(QColor barColor MEMBER m_barColor)
	Q_PROPERTY(QColor barTopColor MEMBER m_barTopColor)
	Q_PROPERTY(QColor backgroundDark MEMBER m_backgroundDark)
	Q_PROPERTY(QColor backgroundLight MEMBER m_backgroundLight)
	Q_PROPERTY(QColor lineColor MEMBER m_lineColor)
	Q_PROPERTY(QColor guideColor MEMBER m_guideColor)
public:
	explicit GraphBars(QWidget* parent = nullptr);

	void setClip(MidiClip* clip);
	MidiClip* clip() const { return m_clip; }
	void setStepProperty(StepProperty property);
	StepProperty stepProperty() const { return m_property; }
	//! x and width of each step column, lined up with the step buttons. In the
	//! coordinates of the parent graph editor, which are those of the track row.
	void setColumns(const QVector<QPair<int, int>>& columns);

protected:
	void paintEvent(QPaintEvent* event) override;
	void mousePressEvent(QMouseEvent* event) override;
	void mouseMoveEvent(QMouseEvent* event) override;
	void mouseReleaseEvent(QMouseEvent* event) override;
	void wheelEvent(QWheelEvent* event) override;
	void leaveEvent(QEvent* event) override;

private:
	QPair<int, int> column(int index) const; //!< x and width in this widget
	int columnAt(int x, bool clampToEdges) const;
	float valueAt(int y) const;
	int yOf(float value) const;
	QRect graphRect() const;
	QPoint barPoint(int column, float value) const; //!< middle of a column, at a value

	void begin(GraphGesture::Kind kind, int column, float value);
	void drag(int column, float value);
	void finish();
	void notifyChanged();
	void describe(int column);

	QPointer<MidiClip> m_clip;
	StepProperty m_property = StepProperty::Velocity;
	QVector<QPair<int, int>> m_columns;

	GraphGesture m_gesture;
	QLine m_rampLine; //!< right-drag preview
	int m_hoverColumn = -1;

	QColor m_barColor;
	QColor m_barTopColor;
	QColor m_backgroundDark;
	QColor m_backgroundLight;
	QColor m_lineColor;
	QColor m_guideColor;
};

} // namespace lmms::gui

#endif // LMMS_GUI_GRAPH_BARS_H
