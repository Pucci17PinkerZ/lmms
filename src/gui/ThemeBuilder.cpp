/*
 * ThemeBuilder.cpp - build a theme from palette + templates at run time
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


#include "ThemeBuilder.h"

#include <algorithm>
#include <cmath>

#include <QApplication>
#include <QDir>
#include <QFile>
#include <QPixmapCache>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QTextStream>

#include "ConfigManager.h"
#include "ControlStyle.h"
#include "LmmsPalette.h"
#include "LmmsStyle.h"
#include "UiScale.h"

namespace lmms::gui
{

namespace
{

const QRegularExpression LineRe(R"(^([a-z][a-z0-9_]*)\s*=\s*(#[0-9a-fA-F]{6})\s*(#.*)?$)");
const QRegularExpression TokenRe(R"(\{\{([a-z][a-z0-9_]*)(:rgb)?\}\})");

QString readText(const QString& path)
{
	QFile f(path);
	if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) { return {}; }
	return QString::fromUtf8(f.readAll());
}

//! "#57a64a" -> "87, 166, 74"
QString toRgb(const QString& hex)
{
	const QColor c(hex);
	return QString("%1, %2, %3").arg(c.red()).arg(c.green()).arg(c.blue());
}

QString palettePath(const QString& themeDir, const QString& palette)
{
	return palette.isEmpty() ? themeDir + "/palette.ini" : themeDir + "/palettes/" + palette + ".ini";
}

//! Search paths with `dir` first (and no older generated folder)
void putFirst(const char* prefix, const QString& dir)
{
	const QString generatedRoot = QFileInfo(ThemeBuilder::outputDir("x")).path();
	QStringList paths;
	for (const QString& p : QDir::searchPaths(prefix))
	{
		if (!p.startsWith(generatedRoot)) { paths << p; }
	}
	if (!dir.isEmpty()) { paths.prepend(dir); }
	QDir::setSearchPaths(prefix, paths);
}

} // namespace


QString ThemeBuilder::themeDir()
{
	if (const char* env = std::getenv("LMMS_THEME_PATH"); env && *env) { return QString::fromLocal8Bit(env); }
	return ConfigManager::inst()->themeDir();
}


QStringList ThemeBuilder::palettes(const QString& themeDir)
{
	QStringList out;
	if (QFile::exists(themeDir + "/palette.ini")) { out << QString(); }
	const QDir dir(themeDir + "/palettes");
	for (const QFileInfo& fi : dir.entryInfoList({"*.ini"}, QDir::Files, QDir::Name))
	{
		out << fi.completeBaseName();
	}
	return out;
}


QMap<QString, QString> ThemeBuilder::readPalette(const QString& themeDir, const QString& palette)
{
	QMap<QString, QString> colors;
	const QString text = readText(palettePath(themeDir, palette));
	for (const QString& raw : text.split('\n'))
	{
		const QString line = raw.trimmed();
		if (line.isEmpty() || line.startsWith('#')) { continue; }
		const auto m = LineRe.match(line);
		if (m.hasMatch()) { colors.insert(m.captured(1), m.captured(2).toLower()); }
	}
	return colors;
}


bool ThemeBuilder::canBuild(const QString& themeDir)
{
	return QFile::exists(themeDir + "/style.css.in") && QFile::exists(themeDir + "/palette.ini");
}


ThemeBuilder::Adjust ThemeBuilder::adjust()
{
	const QStringList v = ConfigManager::inst()->value("ui", "themeadjust", "0,0,0,0").split(',');
	Adjust a;
	if (v.size() == 4)
	{
		a.hue = std::clamp(v[0].toInt(), -180, 180);
		a.saturation = std::clamp(v[1].toInt(), -100, 100);
		a.brightness = std::clamp(v[2].toInt(), -50, 50);
		a.contrast = std::clamp(v[3].toInt(), -50, 50);
	}
	return a;
}


void ThemeBuilder::setAdjust(const Adjust& a)
{
	ConfigManager::inst()->setValue("ui", "themeadjust",
		QString("%1,%2,%3,%4").arg(a.hue).arg(a.saturation).arg(a.brightness).arg(a.contrast));
}


QString ThemeBuilder::currentPalette()
{
	return ConfigManager::inst()->value("ui", "themepalette");
}


QColor ThemeBuilder::adjusted(const QColor& c, const Adjust& a)
{
	if (a.isZero()) { return c; }
	// qreal in Qt5, float in Qt6: read one by one
	float h = static_cast<float>(c.hslHueF());
	float s = static_cast<float>(c.hslSaturationF());
	float l = static_cast<float>(c.lightnessF());
	const float alpha = static_cast<float>(c.alphaF());
	if (h >= 0) { h = std::fmod(h + a.hue / 360.f + 1.f, 1.f); }
	s = std::clamp(s * (1.f + a.saturation / 100.f), 0.f, 1.f);
	l = std::clamp(l + a.brightness / 100.f, 0.f, 1.f);
	l = std::clamp(0.5f + (l - 0.5f) * (1.f + a.contrast / 50.f), 0.f, 1.f);
	return QColor::fromHslF(h, s, l, alpha);
}


bool ThemeBuilder::build(const QString& themeDir, const QString& palette, const QString& outDir, QString* error)
{
	auto colors = readPalette(themeDir, palette);
	// Theme knobs (hue, saturation, ...) on every color
	const Adjust a = adjust();
	if (!a.isZero())
	{
		for (auto it = colors.begin(); it != colors.end(); ++it)
		{
			it.value() = adjusted(QColor(it.value()), a).name();
		}
	}
	if (colors.isEmpty())
	{
		if (error) { *error = QObject::tr("Palette not found: %1").arg(palettePath(themeDir, palette)); }
		return false;
	}
	// A palette must define every color of palette.ini (like build_theme.py)
	for (const QString& name : readPalette(themeDir, {}).keys())
	{
		if (!colors.contains(name))
		{
			if (error) { *error = QObject::tr("Color \"%1\" is missing in this palette").arg(name); }
			return false;
		}
	}
	if (!QDir().mkpath(outDir))
	{
		if (error) { *error = QObject::tr("Cannot create %1").arg(outDir); }
		return false;
	}

	const QDir theme(themeDir);
	for (const QFileInfo& fi : theme.entryInfoList({"*.in"}, QDir::Files))
	{
		QString text = readText(fi.absoluteFilePath());
		QString out;
		int last = 0;
		auto it = TokenRe.globalMatch(text);
		while (it.hasNext())
		{
			const auto m = it.next();
			out += text.mid(last, m.capturedStart() - last);
			const QString value = colors.value(m.captured(1));
			out += value.isEmpty() ? m.captured(0) : (m.captured(2).isEmpty() ? value : toRgb(value));
			last = m.capturedEnd();
		}
		out += text.mid(last);

		QFile target(outDir + "/" + fi.completeBaseName()); // "style.css.in" -> "style.css"
		if (!target.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
		{
			if (error) { *error = QObject::tr("Cannot write %1").arg(target.fileName()); }
			return false;
		}
		target.write(out.toUtf8());
	}
	return true;
}


QString ThemeBuilder::outputDir(const QString& palette)
{
	return QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation)
		+ "/generated-theme/" + (palette.isEmpty() ? QString("base") : palette);
}


void ThemeBuilder::applySavedPalette()
{
	const QString palette = ConfigManager::inst()->value("ui", "themepalette");
	const QString dir = themeDir();
	if ((palette.isEmpty() && adjust().isZero()) || !canBuild(dir)) { return; }
	const QString out = outputDir(palette);
	if (!build(dir, palette, out, nullptr)) { return; }
	putFirst("resources", out);
	putFirst("artwork", out);
}


bool ThemeBuilder::switchPalette(const QString& palette, QString* error)
{
	const QString dir = themeDir();
	if (!canBuild(dir))
	{
		if (error) { *error = QObject::tr("This theme has no palette templates."); }
		return false;
	}

	if (palette.isEmpty() && adjust().isZero())
	{
		// Back to the files shipped with the theme
		putFirst("resources", {});
		putFirst("artwork", {});
	}
	else
	{
		const QString out = outputDir(palette);
		if (!build(dir, palette, out, error)) { return false; }
		putFirst("resources", out);
		putFirst("artwork", out);
	}
	ConfigManager::inst()->setValue("ui", "themepalette", palette);

	// New style sheet + palette now; icons already on screen change at the next start
	QFile css("resources:style.css");
	if (css.open(QIODevice::ReadOnly)) { UiScale::setBaseStyleSheet(QString::fromUtf8(css.readAll())); }
	LmmsPalette pal(nullptr, QApplication::style());
	pal.ensurePolished();
	QApplication::setPalette(pal.palette());
	if (LmmsStyle::s_palette) { *LmmsStyle::s_palette = pal.palette(); }
	QPixmapCache::clear();
	ControlStyle::themeChanged();
	return true;
}

} // namespace lmms::gui
