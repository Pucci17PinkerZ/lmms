/*
 * PatternRenameDialog.h - F2: rename the current pattern, F2 again: next color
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


#ifndef LMMS_GUI_PATTERN_RENAME_DIALOG_H
#define LMMS_GUI_PATTERN_RENAME_DIALOG_H

#include <QDialog>
#include <QPointer>

class QLineEdit;
class QToolButton;

namespace lmms
{
class Track;
}

namespace lmms::gui
{

//! FL Studio F2: small window to rename the current pattern. Pressing F2
//! again (or clicking the swatch) gives the pattern the next color.
class PatternRenameDialog : public QDialog
{
	Q_OBJECT
public:
	PatternRenameDialog(Track* patternTrack, QWidget* parent);

	//! Open it for the current pattern of the pattern editor
	static void openForCurrentPattern(QWidget* parent);

	//! F2 again (the global F2 action calls it while this window is active)
	void nextColor();

private:
	void apply();
	void updateSwatch();

	//! Guarded: the window is not modal, the project can change while it is open
	QPointer<Track> m_track;
	QLineEdit* m_name;
	QToolButton* m_swatch;
	int m_colorIndex = -1;
	QColor m_color;
	bool m_hasColor = false;
};

} // namespace lmms::gui

#endif // LMMS_GUI_PATTERN_RENAME_DIALOG_H
