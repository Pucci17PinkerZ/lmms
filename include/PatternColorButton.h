/*
 * PatternColorButton.h - color of the current pattern, in the pattern editor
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


#ifndef LMMS_GUI_PATTERN_COLOR_BUTTON_H
#define LMMS_GUI_PATTERN_COLOR_BUTTON_H

#include <QToolButton>

class QMenu;

namespace lmms
{
class ComboBoxModel;
class PatternStore;
class Track;
}

namespace lmms::gui
{

//! Swatch next to the pattern selector: shows the current pattern color,
//! click = quick palette (12 colors), other color, or no color.
class PatternColorButton : public QToolButton
{
	Q_OBJECT
public:
	//! `patternModel` is the pattern selector model (changes when the pattern does)
	PatternColorButton(PatternStore* ps, ComboBoxModel* patternModel, QWidget* parent);

	//! Menu with the 12 quick colors + "Other..." + "No color" for `track`
	static void fillColorMenu(QMenu* menu, Track* track, QWidget* dialogParent);

private:
	void refresh();
	Track* currentPatternTrack() const;

	PatternStore* m_ps;
	QMenu* m_menu;
	Track* m_watched = nullptr;
};

} // namespace lmms::gui

#endif // LMMS_GUI_PATTERN_COLOR_BUTTON_H
