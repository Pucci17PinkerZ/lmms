/*
 * ClipBrush.cpp - delete / mute tool dragged over several clips (FL)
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


#include "ClipBrush.h"

#include <QApplication>
#include <QCursor>
#include <QMouseEvent>

#include "ClipView.h"

namespace lmms::gui
{

ClipBrush::ClipBrush(Mode mode) :
	m_mode(mode)
{
	qApp->installEventFilter(this);
}


void ClipBrush::start(Mode mode, ClipView* first)
{
	auto brush = new ClipBrush(mode);
	if (first) { brush->apply(first); }
}


void ClipBrush::apply(ClipView* clip)
{
	if (!clip || m_done.contains(clip)) { return; }
	m_done.insert(clip);
	if (m_mode == Mode::Erase) { clip->remove(QVector<ClipView*>{clip}); }
	else { clip->toggleMute(QVector<ClipView*>{clip}); }
}


bool ClipBrush::eventFilter(QObject* watched, QEvent* event)
{
	if (event->type() == QEvent::MouseMove)
	{
		// The clip under the mouse, if any (its children too: labels, etc.)
		for (QWidget* w = QApplication::widgetAt(QCursor::pos()); w; w = w->parentWidget())
		{
			if (auto clip = qobject_cast<ClipView*>(w)) { apply(clip); break; }
		}
	}
	else if (event->type() == QEvent::MouseButtonRelease)
	{
		qApp->removeEventFilter(this);
		deleteLater();
	}
	return QObject::eventFilter(watched, event);
}

} // namespace lmms::gui
