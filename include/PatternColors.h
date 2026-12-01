/*
 * PatternColors.h - default colors given to new patterns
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


#ifndef LMMS_PATTERN_COLORS_H
#define LMMS_PATTERN_COLORS_H

#include <QColor>

namespace lmms
{

//! 12 colors, readable on dark backgrounds, one per new pattern in turn
//! (pattern 0 red, 1 orange, ... then again). Also the quick color menu.
constexpr int PatternColorCount = 12;

inline QColor patternColor(int index)
{
	static const QRgb colors[PatternColorCount] = {
		0xe0574f, // red
		0xe8873a, // orange
		0xe2bd3f, // yellow
		0x8fc952, // lime
		0x4fb873, // green
		0x43b5a8, // teal
		0x4a9fd8, // blue
		0x6c7fe0, // indigo
		0x9a6fd8, // violet
		0xd066b8, // magenta
		0xd8667f, // pink
		0xa88b6a, // tan
	};
	const int i = ((index % PatternColorCount) + PatternColorCount) % PatternColorCount;
	return QColor(colors[i]);
}

} // namespace lmms

#endif // LMMS_PATTERN_COLORS_H
