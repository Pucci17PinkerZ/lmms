/*
 * ChannelSelector.cpp - FL channel selector LED on pattern editor tracks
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

#include "ChannelSelector.h"

#include <QApplication>
#include <QCursor>
#include <QMouseEvent>

#include "FadeButton.h"
#include "PatternEditor.h"
#include "TrackSelection.h"
#include "TrackView.h"

namespace lmms::gui
{

ChannelSelector* ChannelSelector::inst()
{
	static ChannelSelector s_inst;
	return &s_inst;
}


ChannelSelector::ChannelSelector()
{
	connect(TrackSelection::inst(), &TrackSelection::changed, this, &ChannelSelector::refresh);
}


void ChannelSelector::install(FadeButton* led, TrackView* view)
{
	m_leds.insert(led, view);
	led->installEventFilter(this);
	led->setToolTip(tr("Channel selector"));
	led->setProperty("hintGestures", tr("Click: this one | Right-click: add | Right-drag: several | Double: all"));
	connect(led, &QObject::destroyed, this, [this, led]() { m_leds.remove(led); });
	led->setSelectedOutline(TrackSelection::inst()->isSelected(view->getTrack()));
}


void ChannelSelector::refresh()
{
	for (auto it = m_leds.cbegin(); it != m_leds.cend(); ++it)
	{
		if (!it.value()) { continue; }
		static_cast<FadeButton*>(it.key())->setSelectedOutline(
			TrackSelection::inst()->isSelected(it.value()->getTrack()));
	}
}


bool ChannelSelector::eventFilter(QObject* watched, QEvent* event)
{
	const QPointer<TrackView> view = m_leds.value(watched);
	if (!view) { return QObject::eventFilter(watched, event); }
	auto sel = TrackSelection::inst();
	auto editor = dynamic_cast<PatternEditor*>(view->trackContainerView());
	Track* track = view->getTrack();

	switch (event->type())
	{
		case QEvent::MouseButtonPress:
		{
			const auto button = static_cast<QMouseEvent*>(event)->button();
			if (button == Qt::LeftButton)
			{
				sel->selectOnly(track);
				if (editor) { editor->focusTrack(track); }
			}
			else if (button == Qt::RightButton)
			{
				sel->toggle(track);
				m_dragSelects = sel->isSelected(track);
				m_dragging = true;
			}
			return true; // no LMMS note preview: that is Ctrl+click on the channel button
		}
		case QEvent::MouseMove:
			if (m_dragging)
			{
				// The pressed LED keeps the mouse: look for the LED under the cursor
				QWidget* under = QApplication::widgetAt(QCursor::pos());
				if (const QPointer<TrackView> other = m_leds.value(under); other)
				{
					sel->setSelected(other->getTrack(), m_dragSelects);
				}
			}
			return true;
		case QEvent::MouseButtonRelease:
			m_dragging = false;
			return true;
		case QEvent::MouseButtonDblClick:
			if (static_cast<QMouseEvent*>(event)->button() == Qt::LeftButton && editor) { sel->selectAll(editor); }
			return true;
		case QEvent::ContextMenu:
			return true;
		default:
			return QObject::eventFilter(watched, event);
	}
}

} // namespace lmms::gui
