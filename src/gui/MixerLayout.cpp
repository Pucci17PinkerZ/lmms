/*
 * MixerLayout.cpp - FL mixer layouts: track width, names, effects list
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

#include "MixerLayout.h"

#include <QCoreApplication>
#include <QStringList>
#include <algorithm>

#include "ConfigManager.h"

namespace lmms::gui::MixerLayout
{

namespace
{

// Same order as the Size enum
const SizeInfo s_sizes[SizeCount] = {
	{QT_TRANSLATE_NOOP("MixerLayout", "Compact"), 0, false, false},
	{QT_TRANSLATE_NOOP("MixerLayout", "Wide"), 58, false, false},
	{QT_TRANSLATE_NOOP("MixerLayout", "Extra wide"), 76, true, true},
	{QT_TRANSLATE_NOOP("MixerLayout", "Extra large"), 96, true, true},
};

} // namespace


const SizeInfo& sizeInfo(Size size)
{
	return s_sizes[static_cast<int>(size)];
}


QString modeName(const Mode& mode)
{
	const QString name = QCoreApplication::translate("MixerLayout", sizeInfo(mode.size).name);
	return mode.namesBelow ? QCoreApplication::translate("MixerLayout", "%1 (Alt: names below)").arg(name) : name;
}


Mode current()
{
	// Saved as "size,namesBelow", e.g. "2,1"; anything else gives the LMMS look
	const QStringList parts = ConfigManager::inst()->value("ui", "mixerlayout", "0,0").split(',');
	Mode mode;
	if (parts.size() == 2)
	{
		mode.size = static_cast<Size>(std::clamp(parts[0].toInt(), 0, SizeCount - 1));
		mode.namesBelow = parts[1].toInt() != 0;
	}
	return mode;
}


void setCurrent(const Mode& mode)
{
	ConfigManager::inst()->setValue("ui", "mixerlayout",
		QString("%1,%2").arg(static_cast<int>(mode.size)).arg(mode.namesBelow ? 1 : 0));
}

} // namespace lmms::gui::MixerLayout
