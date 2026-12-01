/*
 * PanelSwitcher.h - [1] [2] [3] [4] buttons to show the main panels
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


#ifndef LMMS_GUI_PANEL_SWITCHER_H
#define LMMS_GUI_PANEL_SWITCHER_H

#include <array>
#include <functional>

#include <QTimer>
#include <QWidget>

class QToolButton;

namespace lmms::gui
{

//! Row of numbered buttons: 1 pattern editor, 2 piano roll, 3 mixer,
//! 4 song editor. Each one runs the action "panel.N" (Alt+N by default)
//! and is lit while its panel is shown.
class PanelSwitcher : public QWidget
{
	Q_OBJECT
public:
	explicit PanelSwitcher(QWidget* parent = nullptr);

	//! The editor widget behind button `index` (0..3)
	static QWidget* panelWidget(int index);
	static bool isShown(int index);

protected:
	bool eventFilter(QObject* watched, QEvent* event) override;

private:
	void refresh();
	void updateTooltips();

	std::array<QToolButton*, 4> m_buttons{};
	QTimer m_timer;
};

} // namespace lmms::gui

#endif // LMMS_GUI_PANEL_SWITCHER_H
