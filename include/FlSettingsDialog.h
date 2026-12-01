/*
 * FlSettingsDialog.h - fork settings: theme, shortcuts, size, controls, layout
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


#ifndef LMMS_GUI_FL_SETTINGS_DIALOG_H
#define LMMS_GUI_FL_SETTINGS_DIALOG_H

#include <QDialog>

class QListWidget;
class QStackedWidget;

namespace lmms::gui
{

//! "Settings" of the fork. Every change applies at once (no OK button);
//! audio / MIDI / paths stay in the LMMS settings dialog.
class FlSettingsDialog : public QDialog
{
	Q_OBJECT
public:
	enum class Page
	{
		Theme,
		Shortcuts,
		Size,
		Controls,
		Layout
	};

	explicit FlSettingsDialog(QWidget* parent);

	//! Open (or bring back) the dialog on `page`
	static void open(QWidget* parent, Page page);

	void showPage(Page page);

private:
	QListWidget* m_nav;
	QStackedWidget* m_pages;
};

// Pages (one file each)
QWidget* createThemePage(QWidget* parent);
QWidget* createShortcutsPage(QWidget* parent);
QWidget* createSizePage(QWidget* parent);
QWidget* createControlsPage(QWidget* parent);
QWidget* createLayoutPage(QWidget* parent);

} // namespace lmms::gui

#endif // LMMS_GUI_FL_SETTINGS_DIALOG_H
