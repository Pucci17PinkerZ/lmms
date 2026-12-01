/*
 * MixerLink.cpp - instrument color and name follow to its mixer channel (FL track mode)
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


#include "MixerLink.h"

#include <QPointer>
#include <QTimer>

#include "ConfigManager.h"
#include "Engine.h"
#include "GuiApplication.h"
#include "InstrumentTrack.h"
#include "Mixer.h"
#include "MixerChannelView.h"
#include "MixerView.h"
#include "Song.h"
#include "TrackContainer.h"

namespace lmms::gui
{

MixerLink* MixerLink::inst()
{
	static MixerLink s_inst;
	return &s_inst;
}


bool MixerLink::enabled()
{
	return ConfigManager::inst()->value("ui", "linkmixer", "1") != "0";
}


void MixerLink::setEnabled(bool on)
{
	ConfigManager::inst()->setValue("ui", "linkmixer", on ? "1" : "0");
}


void MixerLink::watch(TrackContainer* container)
{
	for (Track* t : container->tracks()) { watchTrack(t); }
	// trackAdded comes from the Track constructor: the InstrumentTrack part
	// does not exist yet, so look at the track a moment later
	connect(container, &TrackContainer::trackAdded, this, [this](Track* t) {
		QPointer<Track> guard(t);
		QTimer::singleShot(0, this, [this, guard]() { if (guard) { watchTrack(guard); } });
	});
}


void MixerLink::watchTrack(Track* track)
{
	auto it = dynamic_cast<InstrumentTrack*>(track);
	if (!it) { return; }
	QPointer<InstrumentTrack> guard(it);
	// Remember the name to know if the channel was named after it
	auto lastName = std::make_shared<QString>(it->name());
	connect(it, &Track::colorChanged, this, [this, guard, lastName]() {
		if (guard) { sync(guard, *lastName); }
	});
	connect(it, &Track::nameChanged, this, [this, guard, lastName]() {
		if (!guard) { return; }
		sync(guard, *lastName);
		*lastName = guard->name();
	});
	connect(it->mixerChannelModel(), &IntModel::dataChanged, this, [this, guard, lastName]() {
		if (guard) { sync(guard, *lastName); }
	});
}


void MixerLink::sync(InstrumentTrack* track, const QString& oldName)
{
	if (!enabled() || Engine::getSong()->isLoadingProject()) { return; }
	const int index = track->mixerChannelModel()->value();
	if (index <= 0) { return; } // never the master
	MixerChannel* ch = Engine::mixer()->mixerChannel(index);
	if (!ch) { return; }

	if (track->color()) { ch->setColor(track->color()); }

	// Name: only if the channel still has a default name, or the old track name
	const bool defaultName = ch->m_name.isEmpty() || ch->m_name == QObject::tr("Channel %1").arg(index)
		|| ch->m_name == oldName;
	if (defaultName && ch->m_name != track->name())
	{
		ch->m_name = track->name();
	}

	if (auto view = getGUI() ? getGUI()->mixerView() : nullptr)
	{
		for (auto channelView : view->findChildren<MixerChannelView*>())
		{
			channelView->update();
			for (QWidget* child : channelView->findChildren<QWidget*>()) { child->update(); }
		}
	}
}

} // namespace lmms::gui
