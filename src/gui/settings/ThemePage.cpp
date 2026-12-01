/*
 * ThemePage.cpp - settings page: color palette of the theme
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


#include <QButtonGroup>
#include <QGridLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPainter>
#include <QToolButton>
#include <QVBoxLayout>

#include "ConfigManager.h"
#include "FlSettingsDialog.h"
#include "ThemeBuilder.h"

namespace lmms::gui
{

namespace
{

QString paletteName(const QString& id)
{
	if (id.isEmpty()) { return QObject::tr("Theme colors"); }
	if (id == "fl-default") { return QObject::tr("FL"); }
	QString name = id;
	name.replace('-', ' ');
	name[0] = name[0].toUpper();
	return name;
}

//! A small "screen" painted with the palette: panels, accent, text, notes
QPixmap preview(const QMap<QString, QString>& c, const QSize& size)
{
	auto col = [&c](const char* name, const char* fallback) { return QColor(c.value(name, fallback)); };
	QPixmap pm(size);
	pm.fill(col("bg_dark", "#222"));
	QPainter p(&pm);
	p.setRenderHint(QPainter::Antialiasing);
	const int w = size.width(), h = size.height();
	p.fillRect(QRect(0, 0, w, 14), col("bg_dark", "#222"));                 // top bar
	p.fillRect(QRect(0, 14, w / 5, h - 14), col("bg", "#333"));               // browser
	p.fillRect(QRect(w / 5 + 2, 16, w - w / 5 - 4, h / 2 - 8), col("grid_light", "#444")); // playlist
	for (int i = 0; i < 3; ++i)                                                // clips
	{
		p.fillRect(QRect(w / 5 + 8 + i * 30, 22 + i * 10, 26, 7), i == 1 ? col("clip_pattern", "#48a") : col("accent", "#5a4"));
	}
	p.fillRect(QRect(w / 5 + 2, h / 2 + 10, w - w / 5 - 4, h / 2 - 12), col("bg_light", "#444")); // mixer
	for (int i = 0; i < 6; ++i)                                                // faders
	{
		const int x = w / 5 + 10 + i * 16;
		p.fillRect(QRect(x, h / 2 + 16, 4, h / 2 - 24), col("bevel_dark", "#111"));
		p.fillRect(QRect(x, h - 22 - i * 3, 4, 14 + i * 3), col("meter_ok", "#4b4"));
	}
	p.setPen(col("text", "#ddd"));
	QFont f = p.font();
	f.setPixelSize(9);
	p.setFont(f);
	p.drawText(QRect(4, 0, w, 14), Qt::AlignVCenter, "File  Edit  View  Settings");
	p.setPen(col("lcd_on", "#0d5"));
	p.drawText(QRect(w - 40, 0, 36, 14), Qt::AlignVCenter | Qt::AlignRight, "140");
	return pm;
}

class ThemePage : public QWidget
{
public:
	explicit ThemePage(QWidget* parent) :
		QWidget(parent)
	{
		auto layout = new QVBoxLayout(this);
		layout->setContentsMargins(0, 0, 0, 0);
		auto title = new QLabel(tr("Theme"), this);
		title->setObjectName("settingsTitle");
		layout->addWidget(title);

		const QString dir = ThemeBuilder::themeDir();
		if (!ThemeBuilder::canBuild(dir))
		{
			auto info = new QLabel(tr("The theme in use (%1) has no color palettes. "
				"Choose the \"flstudio\" theme in LMMS settings > Paths to get them.").arg(dir), this);
			info->setWordWrap(true);
			layout->addWidget(info);
			layout->addStretch();
			return;
		}

		auto help = new QLabel(tr("Click a palette: colors change now, some icons at the next start. "
			"Your own palette: copy a file of data/themes/flstudio/palettes and change its colors."), this);
		help->setWordWrap(true);
		layout->addWidget(help);

		auto grid = new QGridLayout;
		auto group = new QButtonGroup(this);
		const QString current = ConfigManager::inst()->value("ui", "themepalette");
		const QStringList ids = ThemeBuilder::palettes(dir);
		for (int i = 0; i < ids.size(); ++i)
		{
			const QString id = ids[i];
			auto b = new QToolButton(this);
			b->setObjectName("layoutChoice");
			b->setCheckable(true);
			b->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
			b->setIconSize(QSize(200, 110));
			b->setIcon(QIcon(preview(ThemeBuilder::readPalette(dir, id), QSize(200, 110))));
			b->setText(paletteName(id));
			b->setChecked(id == current);
			group->addButton(b);
			grid->addWidget(b, i / 3, i % 3);
			connect(b, &QToolButton::clicked, this, [this, id]() {
				QString error;
				if (!ThemeBuilder::switchPalette(id, &error))
				{
					QMessageBox::warning(this, tr("Theme"), error);
				}
			});
		}
		layout->addLayout(grid);
		layout->addStretch();
	}
};

} // namespace


QWidget* createThemePage(QWidget* parent)
{
	return new ThemePage(parent);
}

} // namespace lmms::gui
