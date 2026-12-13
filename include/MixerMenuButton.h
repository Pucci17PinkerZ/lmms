/*
 * MixerMenuButton.h - the FL mixer menu, top left of the mixer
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

#ifndef LMMS_GUI_MIXER_MENU_BUTTON_H
#define LMMS_GUI_MIXER_MENU_BUTTON_H

#include <QPointer>
#include <QToolButton>

class QActionGroup;
class QMenu;

namespace lmms::gui
{

class MixerView;

//! FL: every window has its menu at the top left (rule R3). The mixer's holds
//! the layout views (Compact to Extra large, and their "Alt" views) and the
//! track moves of the manual's Layout section.
class MixerMenuButton : public QToolButton
{
	Q_OBJECT
public:
	explicit MixerMenuButton(MixerView* mixer);

private:
	void refresh(); //!< tick the current view, grey out moves the master cannot do

	QPointer<MixerView> m_mixer;
	QMenu* m_menu;
	QActionGroup* m_layouts;
	QAction* m_moveLeft;
	QAction* m_moveRight;
};

} // namespace lmms::gui

#endif // LMMS_GUI_MIXER_MENU_BUTTON_H
