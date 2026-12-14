/*
 * MuteGestures.cpp - FL gestures on a track's mute button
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

#include "MuteGestures.h"

#include <QMouseEvent>

#include "AutomatableButton.h"
#include "CaptionMenu.h"
#include "Engine.h"
#include "Song.h"
#include "Track.h"
#include "TrackContainer.h"

namespace lmms::gui
{

MuteGestures::MuteGestures(Track* track, AutomatableButton* mute, AutomatableButton* solo) :
	QObject(mute),
	m_track(track),
	m_mute(mute),
	m_solo(solo)
{
	mute->installEventFilter(this);
	mute->setProperty("hintGestures", tr("Ctrl+click: solo | Alt+click: group | Right-click: menu"));
}


bool MuteGestures::eventFilter(QObject* watched, QEvent* event)
{
	if (watched != m_mute) { return QObject::eventFilter(watched, event); }
	if (event->type() == QEvent::MouseButtonPress)
	{
		auto me = static_cast<QMouseEvent*>(event);
		if (me->button() != Qt::LeftButton) { return false; }
		if (me->modifiers() & Qt::ControlModifier) { toggleSolo(); return true; }
		if (me->modifiers() & Qt::AltModifier) { toggleGroupMute(); return true; }
	}
	else if (event->type() == QEvent::ContextMenu)
	{
		showMenu();
		return true;
	}
	return false;
}


void MuteGestures::toggleSolo()
{
	if (auto model = m_solo->model()) { model->setValue(!model->value()); }
}


void MuteGestures::toggleGroupMute()
{
	// The pattern editor's channel groups (FL display filter groups); no group: this track only
	const QString group = m_track->channelGroup();
	const bool mute = !m_track->isMuted();
	for (Track* t : m_track->trackContainer()->tracks())
	{
		if (t == m_track || (!group.isEmpty() && t->channelGroup() == group)) { t->setMuted(mute); }
	}
	Engine::getSong()->setModified();
}


void MuteGestures::showMenu()
{
	CaptionMenu menu(m_track->name());
	const bool soloed = m_solo->model() && m_solo->model()->value();
	menu.addAction(soloed ? tr("Unsolo") : tr("Solo"), this, &MuteGestures::toggleSolo);
	if (!m_track->channelGroup().isEmpty())
	{
		menu.addAction(tr("Mute / unmute group \"%1\"").arg(m_track->channelGroup()), this,
			&MuteGestures::toggleGroupMute);
	}
	menu.addSeparator();
	m_mute->addDefaultActions(&menu);
	menu.exec(QCursor::pos());
}

} // namespace lmms::gui
