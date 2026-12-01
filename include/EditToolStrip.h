/*
 * EditToolStrip.h - FL Studio like tools panel for the editors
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


#ifndef LMMS_GUI_EDIT_TOOL_STRIP_H
#define LMMS_GUI_EDIT_TOOL_STRIP_H

#include <functional>

#include <QList>
#include <QTimer>
#include <QToolBar>

class QActionGroup;

namespace lmms::gui
{

//! Column of big tool icons (draw, delete, select, cut...) on the side of
//! an editor. Each tool runs the editor's own mode switch; the lit tool
//! follows the editor's real mode, whatever changed it (keys, menus).
class EditToolStrip : public QToolBar
{
	Q_OBJECT
public:
	EditToolStrip(QWidget* parent, std::function<int()> currentMode);

	//! Add a tool: `mode` is what currentMode() returns while it is active
	//! `letter`: FL one-key shortcut, active only when the typing keyboard
	//! does not play notes (KeyboardMode, Ctrl+T)
	void addTool(int mode, const QString& iconName, const QString& name,
		const QString& keys, std::function<void()> activate, QChar letter = {});
	//! A button that is not a mode (e.g. zoom in)
	void addCommand(const QString& iconName, const QString& name, const QString& keys, std::function<void()> run,
		QChar letter = {});

protected:
	//! FL context tool menu: middle + right button together, over the editor
	bool eventFilter(QObject* watched, QEvent* event) override;

private:
	void refresh();
	void addLetter(QChar letter, const QString& name, std::function<void()> run);
	void updateLetters();

	std::function<int()> m_currentMode;
	QActionGroup* m_group;
	QList<QPair<int, QAction*>> m_tools;
	QList<QAction*> m_letters; //!< one-key shortcuts (enabled when typing != piano)
	QTimer m_timer;
};

} // namespace lmms::gui

#endif // LMMS_GUI_EDIT_TOOL_STRIP_H
