/*
 * MixerMenuButton.cpp - the FL mixer menu, top left of the mixer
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

#include "MixerMenuButton.h"

#include <QActionGroup>
#include <QMenu>

#include "MixerChannelView.h"
#include "MixerLayout.h"
#include "MixerView.h"

namespace lmms::gui
{

MixerMenuButton::MixerMenuButton(MixerView* mixer) :
	QToolButton(mixer),
	m_mixer(mixer),
	m_menu(new QMenu(this)),
	m_layouts(new QActionGroup(this))
{
	setObjectName("mixerMenuButton");
	setText(tr("Mixer"));
	setToolTip(tr("Mixer menu: layout (Compact to Extra large), move the selected track"));
	setPopupMode(QToolButton::InstantPopup);
	setFocusPolicy(Qt::NoFocus);
	setMenu(m_menu);

	// "8 view modes, from Compact to Extra large" (FL manual, Mixer)
	m_menu->addSection(tr("Layout"));
	for (int i = 0; i < MixerLayout::SizeCount; ++i)
	{
		for (const bool namesBelow : {false, true})
		{
			const MixerLayout::Mode mode{static_cast<MixerLayout::Size>(i), namesBelow};
			QAction* action = m_menu->addAction(MixerLayout::modeName(mode));
			action->setCheckable(true);
			action->setData(i * 2 + (namesBelow ? 1 : 0));
			m_layouts->addAction(action);
			connect(action, &QAction::triggered, this, [this, mode]() {
				if (m_mixer) { m_mixer->setLayoutMode(mode); }
			});
		}
	}

	m_menu->addSection(tr("Selected track"));
	m_moveLeft = m_menu->addAction(tr("Move left") + "\t" + tr("Alt+Left, Shift+Left"), this, [this]() {
		if (m_mixer) { m_mixer->moveChannelLeft(m_mixer->currentMixerChannel()->channelIndex()); }
	});
	m_moveRight = m_menu->addAction(tr("Move right") + "\t" + tr("Alt+Right, Shift+Right"), this, [this]() {
		if (m_mixer) { m_mixer->moveChannelRight(m_mixer->currentMixerChannel()->channelIndex()); }
	});
	m_menu->addAction(tr("Rename") + "\tF2", this, [this]() {
		if (m_mixer) { m_mixer->renameChannel(m_mixer->currentMixerChannel()->channelIndex()); }
	});

	connect(m_menu, &QMenu::aboutToShow, this, &MixerMenuButton::refresh);
}


void MixerMenuButton::refresh()
{
	const MixerLayout::Mode current = MixerLayout::current();
	const int id = static_cast<int>(current.size) * 2 + (current.namesBelow ? 1 : 0);
	for (QAction* action : m_layouts->actions()) { action->setChecked(action->data().toInt() == id); }

	const int index = m_mixer && m_mixer->currentMixerChannel() ? m_mixer->currentMixerChannel()->channelIndex() : 0;
	m_moveLeft->setEnabled(index > 1);   // the master and the first track stay put
	m_moveRight->setEnabled(index > 0);
}

} // namespace lmms::gui
