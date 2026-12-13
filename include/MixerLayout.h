/*
 * MixerLayout.h - FL mixer layouts: track width, names, effects list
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

#ifndef LMMS_GUI_MIXER_LAYOUT_H
#define LMMS_GUI_MIXER_LAYOUT_H

#include <QString>

namespace lmms::gui::MixerLayout
{

//! FL Mixer > layout menu: "8 view modes, from Compact to Extra large": four
//! sizes, each with an "Alt" view that puts the track names under the meters.
//! The two largest list the effects of each track under it.
enum class Size
{
	Compact,   //!< the LMMS width
	Wide,
	ExtraWide,
	ExtraLarge
};

constexpr int SizeCount = 4;

struct Mode
{
	Size size = Size::Compact;
	bool namesBelow = false; //!< "Alt" view: name under the fader and meter
};

struct SizeInfo
{
	const char* name;    //!< menu text (translated in the "MixerLayout" context)
	int width;           //!< track width in px; 0 = the natural LMMS width
	bool nameAcross;     //!< room to write the name horizontally
	bool effectsList;    //!< effects of the track listed under it (FL Extra large)
};

const SizeInfo& sizeInfo(Size size);

//! Text for the menu, e.g. "Wide" or "Wide (Alt: names below)"
QString modeName(const Mode& mode);

//! The view chosen in the mixer menu, kept in the user settings ("ui", "mixerlayout")
Mode current();
void setCurrent(const Mode& mode);

} // namespace lmms::gui::MixerLayout

#endif // LMMS_GUI_MIXER_LAYOUT_H
