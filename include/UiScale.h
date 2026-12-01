/*
 * UiScale.h - interface size: global scale + text size per zone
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


#ifndef LMMS_GUI_UI_SCALE_H
#define LMMS_GUI_UI_SCALE_H

#include <QString>

namespace lmms::gui
{

//! Global scale (QT_SCALE_FACTOR, read at start) and text size of a few
//! zones (browser, panel tabs, menus), added after the theme style sheet.
class UiScale
{
public:
	//! Zones with their own text size (percent, 100 = theme size)
	enum class Zone
	{
		Browser,
		Tabs,
		Menus
	};

	//! Before QApplication exists: set QT_SCALE_FACTOR from the config file
	//! (ui/scale). Reads -c/--config from argv like LMMS does.
	static void applyEnvironment(int argc, char** argv);

	static double globalScale();
	static void setGlobalScale(double scale); //!< saved, used at next start

	static int zonePercent(Zone zone);
	static void setZonePercent(Zone zone, int percent); //!< saved and applied now

	//! The theme style sheet changed (load / palette switch): keep it and
	//! apply it with the zone rules after it
	static void setBaseStyleSheet(const QString& css);

	//! FL "High visibility": thick outlines on hover and focus (ui/highvis)
	static bool highVisibility();
	static void setHighVisibility(bool on);
	static void reapply();

private:
	static QString zoneStyleSheet();
};

} // namespace lmms::gui

#endif // LMMS_GUI_UI_SCALE_H
