/*
 * MixerFxList.cpp - effects of a mixer track, listed under it (FL Extra large view)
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

#include "MixerFxList.h"

#include <QMenu>
#include <QMouseEvent>
#include <QPainter>

#include "Effect.h"
#include "EffectRackView.h"
#include "EffectView.h"
#include "GuiApplication.h"
#include "HintBar.h"
#include "MainWindow.h"

namespace lmms::gui
{

MixerFxList::MixerFxList(EffectRackView* rack, QWidget* parent) :
	QWidget(parent),
	m_rack(rack)
{
	setObjectName("mixerFxList");
	setMouseTracking(true);
	setFixedHeight(Rows * RowHeight);
	QFont small = font();
	small.setPixelSize(10);
	setFont(small);
	// The theme sets these (qproperty-*); fallbacks for the LMMS default theme
	m_textColor = palette().color(QPalette::WindowText);
	m_dimTextColor = palette().color(QPalette::Mid);
	m_slotColor = palette().color(QPalette::Base).darker(130);
	m_hoverColor = palette().color(QPalette::Highlight);
	m_hoverColor.setAlpha(70);

	connect(rack, &EffectRackView::effectsChanged, this, [this]() { update(); });
	// A bypassed effect is shown dimmed: watch the on/off switches
	connect(getGUI()->mainWindow(), &MainWindow::periodicUpdate, this, &MixerFxList::checkBypass);
}


int MixerFxList::shownEffects() const
{
	const int count = m_rack ? m_rack->effectCount() : 0;
	return count < Rows ? count : Rows - 1; // the last row then says how many more
}


bool MixerFxList::isEmptySlot(int row) const
{
	return m_rack && m_rack->effectCount() < Rows && row == m_rack->effectCount();
}


int MixerFxList::rowAt(int y) const
{
	const int row = y / RowHeight;
	return row >= 0 && row < Rows ? row : -1;
}


void MixerFxList::paintEvent(QPaintEvent*)
{
	QPainter p(this);
	p.fillRect(rect(), m_slotColor);
	const int shown = shownEffects();
	const int total = m_rack ? m_rack->effectCount() : 0;
	for (int row = 0; row < Rows; ++row)
	{
		const QRect r(0, row * RowHeight, width(), RowHeight - 1);
		if (row == m_hover && (row < shown || isEmptySlot(row) || total >= Rows)) { p.fillRect(r, m_hoverColor); }
		p.fillRect(0, r.bottom() + 1, width(), 1, palette().color(QPalette::Window)); // row separator
		const QRect text = r.adjusted(3, 0, -2, 0);
		if (row < shown)
		{
			const Effect* effect = m_rack->effectView(row)->effect();
			p.setPen(effect->isEnabled() ? m_textColor : m_dimTextColor);
			p.drawText(text, Qt::AlignVCenter | Qt::AlignLeft,
				fontMetrics().elidedText(effect->displayName(), Qt::ElideRight, text.width()));
		}
		else if (isEmptySlot(row))
		{
			p.setPen(m_dimTextColor);
			p.drawText(text, Qt::AlignCenter, "+");
		}
		else if (total >= Rows && row == Rows - 1)
		{
			p.setPen(m_dimTextColor);
			p.drawText(text, Qt::AlignCenter, tr("+%1 more").arg(total - shown));
		}
	}
}


void MixerFxList::mousePressEvent(QMouseEvent* event)
{
	const int row = rowAt(event->pos().y());
	if (!m_rack || row < 0) { event->ignore(); return; }
	if (row < shownEffects())
	{
		EffectView* view = m_rack->effectView(row);
		if (event->button() == Qt::RightButton)
		{
			effectMenu(row, event->globalPos());
			event->accept();
			return;
		}
		if (event->button() == Qt::LeftButton) { view->editControls(); }
	}
	else if (isEmptySlot(row) && (event->button() == Qt::RightButton || event->button() == Qt::LeftButton))
	{
		m_rack->addEffect();
		event->accept();
		return;
	}
	// The track gets selected too: its full rack shows on the right
	event->ignore();
}


void MixerFxList::effectMenu(int index, const QPoint& globalPos)
{
	EffectView* view = m_rack->effectView(index);
	QMenu menu(this);
	QAction* open = menu.addAction(tr("Open"));
	QAction* up = menu.addAction(tr("Move up"));
	QAction* down = menu.addAction(tr("Move down"));
	menu.addSeparator();
	QAction* remove = menu.addAction(tr("Remove"));
	up->setEnabled(index > 0);
	down->setEnabled(index < m_rack->effectCount() - 1);

	QAction* chosen = menu.exec(globalPos);
	// The rack may have changed while the menu was open
	if (!chosen || !m_rack || m_rack->effectView(index) != view) { return; }
	if (chosen == open) { view->editControls(); }
	else if (chosen == up) { m_rack->moveUp(view); }
	else if (chosen == down) { m_rack->moveDown(view); }
	else if (chosen == remove) { m_rack->deletePlugin(view); }
}


void MixerFxList::mouseMoveEvent(QMouseEvent* event)
{
	const int row = rowAt(event->pos().y());
	if (row != m_hover)
	{
		m_hover = row;
		update();
	}
	describe(row);
}


void MixerFxList::leaveEvent(QEvent*)
{
	m_hover = -1;
	update();
}


void MixerFxList::describe(int row)
{
	if (!m_rack || row < 0) { return; }
	if (row < shownEffects())
	{
		const Effect* effect = m_rack->effectView(row)->effect();
		HintBar::describe(this, effect->displayName(), effect->isEnabled() ? tr("On") : tr("Bypassed"),
			tr("Click: open | Right-click: move, remove"));
	}
	else if (isEmptySlot(row))
	{
		HintBar::describe(this, tr("Empty effect slot"), QString(), tr("Click or right-click: add an effect"));
	}
	else if (m_rack->effectCount() >= Rows && row == Rows - 1)
	{
		HintBar::describe(this, tr("%1 more effects").arg(m_rack->effectCount() - shownEffects()), QString(),
			tr("Click: show the whole rack on the right"));
	}
}


void MixerFxList::checkBypass()
{
	if (!isVisible() || !m_rack) { return; }
	QVector<bool> enabled;
	for (int i = 0; i < shownEffects(); ++i) { enabled.append(m_rack->effectView(i)->effect()->isEnabled()); }
	if (enabled != m_enabled)
	{
		m_enabled = enabled;
		update();
	}
}

} // namespace lmms::gui
