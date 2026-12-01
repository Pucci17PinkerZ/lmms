/*
 * ThemeBuilder.h - build a theme from palette + templates at run time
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


#ifndef LMMS_GUI_THEME_BUILDER_H
#define LMMS_GUI_THEME_BUILDER_H

#include <QMap>
#include <QString>
#include <QStringList>

namespace lmms::gui
{

//! Same job as data/themes/build_theme.py, inside LMMS: replace {{name}} /
//! {{name:rgb}} in every "*.in" of a theme with the colors of a palette.
//! Used by Settings > Theme to change the palette without a rebuild.
class ThemeBuilder
{
public:
	//! Palettes of a theme: "" (palette.ini) then palettes/*.ini base names
	static QStringList palettes(const QString& themeDir);

	//! Colors of a palette ("" = palette.ini). Empty map if not found.
	static QMap<QString, QString> readPalette(const QString& themeDir, const QString& palette);

	//! True if the theme has templates (so it can change palette)
	static bool canBuild(const QString& themeDir);

	//! Write the generated files of `palette` into `outDir`. False + error on failure.
	static bool build(const QString& themeDir, const QString& palette, const QString& outDir, QString* error);

	//! Folder for the generated files of a palette (in the user data dir)
	static QString outputDir(const QString& palette);

	//! At startup: if the user picked a palette, build it and put it first
	//! in the theme search paths. Call before the style is created.
	static void applySavedPalette();

	//! Now: build `palette`, use it, reload the style sheet. Saves the choice.
	static bool switchPalette(const QString& palette, QString* error);

	//! Theme folder in use (LMMS_THEME_PATH or the configured theme)
	static QString themeDir();
};

} // namespace lmms::gui

#endif // LMMS_GUI_THEME_BUILDER_H
