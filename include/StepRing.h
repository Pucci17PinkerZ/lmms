/*
 * StepRing.h - the ring of step LEDs of the FL advanced fill tool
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

#ifndef LMMS_GUI_STEP_RING_H
#define LMMS_GUI_STEP_RING_H

#include <QVector>
#include <QWidget>

namespace lmms::gui
{

//! FL advanced fill tool: one LED per step around a circle, the first step at the
//! top (marked by an arrow), going clockwise. A click switches a step when editable.
class StepRing : public QWidget
{
	Q_OBJECT
	Q_PROPERTY(QColor onColor MEMBER m_onColor)
	Q_PROPERTY(QColor offColor MEMBER m_offColor)
public:
	explicit StepRing(QWidget* parent = nullptr);

	void setSteps(const QVector<bool>& steps);
	void setEditable(bool editable) { m_editable = editable; }
	QSize sizeHint() const override { return {180, 180}; }

signals:
	void stepClicked(int step);

protected:
	void paintEvent(QPaintEvent* event) override;
	void mousePressEvent(QMouseEvent* event) override;

private:
	QPointF ledCenter(int step) const;
	double ledRadius() const;

	QVector<bool> m_steps;
	bool m_editable = false;
	QColor m_onColor;
	QColor m_offColor;
};

} // namespace lmms::gui

#endif // LMMS_GUI_STEP_RING_H
