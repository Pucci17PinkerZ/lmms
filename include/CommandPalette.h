/*
 * CommandPalette.h - search and run any action (Ctrl+Tab)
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


#ifndef LMMS_GUI_COMMAND_PALETTE_H
#define LMMS_GUI_COMMAND_PALETTE_H

#include <QDialog>

class QLineEdit;
class QListWidget;

namespace lmms::gui
{

//! VS Code like palette: type a few letters, Enter runs the action.
//! Lists every action of the ShortcutManager with its keys.
class CommandPalette : public QDialog
{
	Q_OBJECT
public:
	explicit CommandPalette(QWidget* parent);

	//! Show the palette over `parent` (one at a time)
	static void open(QWidget* parent);

	//! Fuzzy score of `text` for `query` (letters in order). -1 = no match.
	static int score(const QString& query, const QString& text);

protected:
	bool eventFilter(QObject* watched, QEvent* event) override;

private:
	void fill(const QString& query);
	void runCurrent();

	QLineEdit* m_search;
	QListWidget* m_list;
};

} // namespace lmms::gui

#endif // LMMS_GUI_COMMAND_PALETTE_H
