/*
 * BrowserTree.h - the side bar browsers as one collapsible tree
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


#ifndef LMMS_GUI_BROWSER_TREE_H
#define LMMS_GUI_BROWSER_TREE_H

#include <QList>
#include <QWidget>

class QToolButton;
class QVBoxLayout;

namespace lmms::gui
{

class SideBarWidget;

//! Same browsers as the LMMS side bar (instruments, favorites, projects,
//! samples, presets, home, root), shown as one tree: a row per category
//! that opens / closes in place. Open rows share the height.
class BrowserTree : public QWidget
{
	Q_OBJECT
public:
	explicit BrowserTree(QWidget* parent = nullptr);

	//! Add a category; `iconName` is a theme icon (16 px)
	void addSection(SideBarWidget* content, const QString& iconName);

	//! Restore the open rows (config ui/browseropen), call after adding all
	void restoreOpenSections();

	void setOpen(int index, bool open);
	//! Put the cursor in the search field of the first open category
	//! (opens "My Samples" if none is open)
	void focusSearch();
	bool isOpen(int index) const;

private:
	struct Section
	{
		QToolButton* header;
		SideBarWidget* content;
		QString iconName;
	};

	void updateHeader(int index);
	void saveOpenSections() const;

	QVBoxLayout* m_layout;
	QList<Section> m_sections;
};

} // namespace lmms::gui

#endif // LMMS_GUI_BROWSER_TREE_H
