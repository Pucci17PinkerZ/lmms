/*
 * MixerChannelViewFL.cpp - FL additions to the mixer track: layouts, Shift+wheel move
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

#include "MixerChannelView.h"

#include <QFontMetrics>
#include <QGraphicsProxyWidget>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QWheelEvent>
#include <algorithm>

#include "Fader.h"
#include "LcdWidget.h"
#include "Mixer.h"
#include "MixerFxList.h"

namespace lmms::gui
{

namespace
{
constexpr int NameLength = 65;   //!< the LMMS name field, written along the track
constexpr int NameMargin = 8;    //!< room left and right of a name written across
}


void MixerChannelView::setLayoutMode(const MixerLayout::Mode& mode)
{
	const MixerLayout::SizeInfo& size = MixerLayout::sizeInfo(mode.size);
	const int width = size.width > 0 ? std::max(size.width, m_naturalWidth) : m_naturalWidth;

	// The name: along the track (LMMS), or across it when the track is wide enough
	const int nameLength = size.nameAcross ? width - NameMargin : NameLength;
	m_renameLineEdit->setFixedWidth(nameLength);
	m_renameLineEdit->setAlignment(size.nameAcross ? Qt::AlignHCenter : Qt::AlignLeft);
	m_renameProxy->setRotation(size.nameAcross ? 0 : -90);
	const QRectF nameBox = m_renameProxy->sceneBoundingRect();
	m_renameLineEditView->scene()->setSceneRect(nameBox);
	m_renameLineEditView->setFixedSize(static_cast<int>(nameBox.width()) + 5, static_cast<int>(nameBox.height()) + 5);
	if (!m_inRename)
	{
		const QFontMetrics metrics(m_renameLineEdit->font());
		m_renameLineEdit->setText(metrics.elidedText(mixerChannel()->m_name, Qt::ElideRight, nameLength));
	}

	// "Alt" views: the name goes under the fader and its meter
	auto mainLayout = static_cast<QVBoxLayout*>(layout());
	mainLayout->removeWidget(m_renameLineEditView);
	const QWidget* before = mode.namesBelow ? static_cast<QWidget*>(m_fader) : m_channelNumberLcd;
	mainLayout->insertWidget(mainLayout->indexOf(const_cast<QWidget*>(before)) + 1, m_renameLineEditView, 0,
		Qt::AlignHCenter);

	// FL Extra large: the effects in use, at the bottom of the track
	m_fxList->setVisible(size.effectsList);

	if (size.width > 0) { setFixedWidth(width); }
	else
	{
		setMinimumWidth(0);
		setMaximumWidth(QWIDGETSIZE_MAX);
	}
	updateGeometry();
}


bool MixerChannelView::moveByWheel(QWheelEvent* event)
{
	if (event->modifiers() != Qt::ShiftModifier || isMasterChannel()) { return false; }
	// Some systems turn Shift+wheel into a horizontal wheel
	const int delta = event->angleDelta().y() != 0 ? event->angleDelta().y() : event->angleDelta().x();
	if (delta == 0) { return false; }
	if (delta > 0) { moveChannelLeft(); }
	else { moveChannelRight(); }
	event->accept();
	return true;
}


void MixerChannelView::wheelEvent(QWheelEvent* event)
{
	if (!moveByWheel(event)) { QWidget::wheelEvent(event); }
}

} // namespace lmms::gui
