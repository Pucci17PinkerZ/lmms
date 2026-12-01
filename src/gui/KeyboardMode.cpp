/*
 * KeyboardMode.cpp - typing keyboard plays notes, or runs one-letter tools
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


#include "KeyboardMode.h"

#include "ConfigManager.h"

namespace lmms::gui
{

KeyboardMode* KeyboardMode::inst()
{
	static KeyboardMode s_inst;
	return &s_inst;
}


KeyboardMode::KeyboardMode() :
	m_typingToPiano(ConfigManager::inst()->value("ui", "typingpiano", "1") != "0")
{
}


void KeyboardMode::setTypingToPiano(bool on)
{
	if (on == m_typingToPiano) { return; }
	m_typingToPiano = on;
	ConfigManager::inst()->setValue("ui", "typingpiano", on ? "1" : "0");
	emit changed(on);
}

} // namespace lmms::gui
