/*
 * UiScale.cpp - interface size: global scale + text size per zone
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


#include "UiScale.h"

#include <QApplication>
#include <QDir>
#include <QDomDocument>
#include <QFile>
#include <QFileInfo>
#include <QPalette>
#include <QTextStream>

#include "ConfigManager.h"

namespace lmms::gui
{

namespace
{

QString s_baseCss;

const char* zoneKey(UiScale::Zone zone)
{
	switch (zone)
	{
		case UiScale::Zone::Browser: return "scalebrowser";
		case UiScale::Zone::Tabs: return "scaletabs";
		case UiScale::Zone::Menus: return "scalemenus";
	}
	return "scalebrowser";
}

//! The config file ConfigManager will use, found before QApplication exists.
//! Same priority as ConfigManager: -c/--config, then a development build
//! (CMakeCache.txt next to the program), then portable mode, then ~/.lmmsrc.xml.
QString startupConfigFile(int argc, char** argv)
{
	for (int i = 1; i + 1 < argc; ++i)
	{
		const QString arg = QString::fromLocal8Bit(argv[i]);
		if (arg == "-c" || arg == "--config") { return QString::fromLocal8Bit(argv[i + 1]); }
	}

	QString exe = QFileInfo(QStringLiteral("/proc/self/exe")).symLinkTarget();
	if (exe.isEmpty() && argc > 0) { exe = QFileInfo(QString::fromLocal8Bit(argv[0])).absoluteFilePath(); }
	QDir appDir = QFileInfo(exe).absoluteDir();
	if (appDir.dirName() == "tests") { appDir.cdUp(); }

	QFile cmakeCache(appDir.absoluteFilePath("CMakeCache.txt"));
	if (cmakeCache.open(QIODevice::ReadOnly))
	{
		QTextStream stream(&cmakeCache);
		while (!stream.atEnd())
		{
			const QString line = stream.readLine();
			if (line.startsWith("lmms_BINARY_DIR:"))
			{
				return line.section('=', -1).trimmed() + "/.lmmsrc.xml";
			}
		}
	}

	const QString programDir = QFileInfo(exe).absolutePath();
	if (QFileInfo::exists(programDir + PORTABLE_MODE_FILE)) { return programDir + "/.lmmsrc.xml"; }

	return QDir::home().absolutePath() + "/.lmmsrc.xml";
}

} // namespace


void UiScale::applyEnvironment(int argc, char** argv)
{
	// The user (or the desktop) already chose a factor: keep it
	if (qEnvironmentVariableIsSet("QT_SCALE_FACTOR")) { return; }

	QFile file(startupConfigFile(argc, argv));
	if (!file.open(QIODevice::ReadOnly)) { return; }
	QDomDocument doc;
	if (!doc.setContent(&file)) { return; }
	const QDomElement ui = doc.documentElement().firstChildElement("ui");
	bool ok = false;
	const double scale = ui.attribute("scale").toDouble(&ok);
	if (ok && scale >= 0.5 && scale <= 3.0 && std::abs(scale - 1.0) > 0.01)
	{
		qputenv("QT_SCALE_FACTOR", QByteArray::number(scale, 'f', 2));
	}
}


double UiScale::globalScale()
{
	bool ok = false;
	const double s = ConfigManager::inst()->value("ui", "scale", "1").toDouble(&ok);
	return ok && s > 0 ? s : 1.0;
}


void UiScale::setGlobalScale(double scale)
{
	ConfigManager::inst()->setValue("ui", "scale", QString::number(scale, 'f', 2));
}


int UiScale::zonePercent(Zone zone)
{
	bool ok = false;
	const int p = ConfigManager::inst()->value("ui", zoneKey(zone), "100").toInt(&ok);
	return ok ? std::clamp(p, 60, 250) : 100;
}


void UiScale::setZonePercent(Zone zone, int percent)
{
	ConfigManager::inst()->setValue("ui", zoneKey(zone), QString::number(std::clamp(percent, 60, 250)));
	reapply();
}


void UiScale::setBaseStyleSheet(const QString& css)
{
	s_baseCss = css;
	reapply();
}


void UiScale::reapply()
{
	if (!qApp) { return; }
	qApp->setStyleSheet(s_baseCss + zoneStyleSheet());
}


bool UiScale::highVisibility()
{
	return ConfigManager::inst()->value("ui", "highvis", "0") == "1";
}


void UiScale::setHighVisibility(bool on)
{
	ConfigManager::inst()->setValue("ui", "highvis", on ? "1" : "0");
	reapply();
}


QString UiScale::zoneStyleSheet()
{
	// Only zones the user changed get a rule (100 % = the theme decides)
	QString css;
	if (highVisibility())
	{
		// Thick outlines where the mouse / keyboard is: easier to follow
		// Theme accent (LMMS palette "windowText"); no widget creation here,
		// this also runs while the style is being built at startup
		const QString accent = QApplication::palette().color(QPalette::WindowText).name();
		css += QString("\nQToolButton:hover, QPushButton:hover, QComboBox:hover, QCheckBox:hover, "
			"QRadioButton:hover { border: 2px solid %1; }\n"
			"QLineEdit:focus, QComboBox:focus, QAbstractSpinBox:focus, QTreeView:focus, QListView:focus, "
			"QPushButton:focus, QToolButton:focus { border: 2px solid %1; }\n"
			"QMenu::item:selected { border: 1px solid %1; }\n"
			"QScrollBar:vertical { min-width: 14px; } QScrollBar:horizontal { min-height: 14px; }\n").arg(accent);
	}
	auto px = [](int base, int percent) { return std::max(7, base * percent / 100); };

	if (const int p = zonePercent(Zone::Browser); p != 100)
	{
		css += QString("\n#browserTree, #browserTree QTreeView, #browserTree QLineEdit, "
			"#browserTree QCheckBox, #browserTreeHeader { font-size: %1px; }\n").arg(px(12, p));
		css += QString("#browserTree QTreeView::item { min-height: %1px; }\n").arg(px(18, p));
	}
	if (const int p = zonePercent(Zone::Tabs); p != 100)
	{
		css += QString("\nads--CDockWidgetTab QLabel { font-size: %1px; }\n").arg(px(11, p));
		css += QString("ads--CDockWidgetTab { min-height: %1px; }\n").arg(px(24, p));
	}
	if (const int p = zonePercent(Zone::Menus); p != 100)
	{
		css += QString("\nQMenuBar, QMenu { font-size: %1px; }\n").arg(px(12, p));
	}
	return css;
}

} // namespace lmms::gui
