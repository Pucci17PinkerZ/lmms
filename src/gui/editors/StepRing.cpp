/*
 * StepRing.cpp - the ring of step LEDs of the FL advanced fill tool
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

#include "StepRing.h"

#include <QMouseEvent>
#include <QPainter>
#include <QtMath>
#include <algorithm>

namespace lmms::gui
{

StepRing::StepRing(QWidget* parent) :
	QWidget(parent)
{
	setObjectName("stepRing");
	setMinimumSize(160, 160);
	// The theme sets these (qproperty-*); fallbacks for the LMMS default theme
	m_onColor = palette().color(QPalette::Highlight);
	m_offColor = palette().color(QPalette::Base);
}


void StepRing::setSteps(const QVector<bool>& steps)
{
	m_steps = steps;
	update();
}


double StepRing::ledRadius() const
{
	const int n = std::max(1, static_cast<int>(m_steps.size()));
	const double ring = std::min(width(), height()) / 2.0 - 14;
	// Leave a gap between neighbours, and never more than 9 px
	return std::clamp(ring * M_PI / n * 0.4, 2.5, 9.0);
}


QPointF StepRing::ledCenter(int step) const
{
	const int n = std::max(1, static_cast<int>(m_steps.size()));
	const double ring = std::min(width(), height()) / 2.0 - 14;
	const double angle = -M_PI / 2 + 2 * M_PI * step / n; // step 0 at the top, clockwise
	return {width() / 2.0 + ring * std::cos(angle), height() / 2.0 + ring * std::sin(angle)};
}


void StepRing::paintEvent(QPaintEvent*)
{
	QPainter p(this);
	p.setRenderHint(QPainter::Antialiasing);
	const double r = ledRadius();
	// The arrow marks the first step (start of the bar)
	const QPointF top = ledCenter(0);
	p.setPen(Qt::NoPen);
	p.setBrush(palette().color(QPalette::WindowText));
	p.drawPolygon(QPolygonF({top + QPointF(-4, -r - 9), top + QPointF(4, -r - 9), top + QPointF(0, -r - 3)}));
	for (int i = 0; i < m_steps.size(); ++i)
	{
		p.setPen(QPen(palette().color(QPalette::Shadow), 1));
		p.setBrush(m_steps[i] ? m_onColor : m_offColor);
		p.drawEllipse(ledCenter(i), r, r);
	}
}


void StepRing::mousePressEvent(QMouseEvent* event)
{
	if (!m_editable || event->button() != Qt::LeftButton) { return; }
	const double r = ledRadius() + 3;
	for (int i = 0; i < m_steps.size(); ++i)
	{
		const QPointF d = ledCenter(i) - event->pos();
		if (d.x() * d.x() + d.y() * d.y() <= r * r)
		{
			emit stepClicked(i);
			return;
		}
	}
}

} // namespace lmms::gui
