/*
 * PatternRackBar.h - + / - buttons under the pattern editor tracks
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


#ifndef LMMS_GUI_PATTERN_RACK_BAR_H
#define LMMS_GUI_PATTERN_RACK_BAR_H

#include <QWidget>

class QComboBox;
class QMenu;

namespace lmms
{
class PatternStore;
class Track;
}

namespace lmms::gui
{

//! FL channel rack style bar: "+" adds an instrument (or a sample /
//! automation track), "-" removes a track of the pattern editor.
class PatternRackBar : public QWidget
{
	Q_OBJECT
public:
	PatternRackBar(PatternStore* ps, QWidget* parent);

	//! New instrument track in the pattern editor, playing `plugin`
	static void addInstrument(PatternStore* ps, const QString& plugin);
	//! The native instruments, as actions adding one to the pattern editor
	static void fillInstrumentMenu(QMenu* menu, PatternStore* ps);
	//! Remove `track` (asks first if the user wants the warning)
	static void removeTrack(Track* track, QWidget* parent);

private:
	void fillAddMenu();
	void fillRemoveMenu();
	void fillSelectionMenu();
	void refreshGroups();

	// Group actions on the selected tracks (FL channel rack menu)
	void cloneSelected();
	void deleteSelected();
	void moveSelected(bool up);
	void colorSelected(bool gradient);
	void groupSelected();

	PatternStore* m_ps;
	QMenu* m_addMenu;
	QMenu* m_removeMenu;
	QMenu* m_selectionMenu;
	QComboBox* m_groups;
};

} // namespace lmms::gui

#endif // LMMS_GUI_PATTERN_RACK_BAR_H
