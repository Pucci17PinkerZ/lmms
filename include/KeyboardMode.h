/*
 * KeyboardMode.h - typing keyboard plays notes, or runs one-letter tools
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


#ifndef LMMS_GUI_KEYBOARD_MODE_H
#define LMMS_GUI_KEYBOARD_MODE_H

#include <QObject>

#include "lmms_export.h"

namespace lmms::gui
{

//! FL "Typing keyboard to piano" switch (Ctrl+T).
//! On (LMMS default): letters play notes in the piano roll.
//! Off: letters are tool shortcuts (P draw, B paint, D delete, T mute, C cut,
//! E select, Z zoom, Y play) in the piano roll and the playlist.
class LMMS_EXPORT KeyboardMode : public QObject
{
	Q_OBJECT
public:
	static KeyboardMode* inst();

	bool typingToPiano() const { return m_typingToPiano; }
	void setTypingToPiano(bool on); //!< saved in the config (ui/typingpiano)
	void toggle() { setTypingToPiano(!m_typingToPiano); }

signals:
	void changed(bool typingToPiano);

private:
	KeyboardMode();
	bool m_typingToPiano = true;
};

} // namespace lmms::gui

#endif // LMMS_GUI_KEYBOARD_MODE_H
