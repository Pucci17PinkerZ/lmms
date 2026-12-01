/*
 * WelcomeDialog.cpp - first start: pick a layout, then see the tips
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


#include "WelcomeDialog.h"

#include <QCheckBox>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QToolButton>
#include <QVBoxLayout>

#include "ConfigManager.h"
#include "DockLayout.h"
#include "TipsDialog.h"

namespace lmms::gui
{

WelcomeDialog::WelcomeDialog(QWidget* parent) :
	QDialog(parent)
{
	setObjectName("welcomeDialog");
	setWindowTitle(tr("Welcome to LMMS FL"));

	auto layout = new QVBoxLayout(this);
	layout->setContentsMargins(20, 18, 20, 14);
	layout->setSpacing(10);

	auto title = new QLabel(tr("How do you like to work?"), this);
	title->setObjectName("welcomeTitle");
	layout->addWidget(title);
	auto help = new QLabel(tr("Pick a layout. You can change it any time: Settings > Layout, "
		"Ctrl+Alt+L, or drag the panel tabs."), this);
	layout->addWidget(help);

	auto grid = new QGridLayout;
	grid->setSpacing(10);
	const QStringList ids = DockLayout::presetIds();
	for (int i = 0; i < ids.size(); ++i)
	{
		const QString id = ids[i];
		auto b = new QToolButton(this);
		b->setObjectName("layoutChoice");
		b->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
		b->setIconSize(QSize(240, 140));
		b->setIcon(QIcon(DockLayout::presetThumbnail(id, QSize(240, 140))));
		b->setText(DockLayout::presetName(id));
		b->setToolTip(DockLayout::presetDescription(id));
		b->setFixedSize(264, 176);
		grid->addWidget(b, i / 2, i % 2);
		connect(b, &QToolButton::clicked, this, [this, id]() {
			if (auto dock = DockLayout::instance()) { dock->applyPreset(id); }
			accept();
		});
		if (i == 0) { b->setFocus(); }
	}
	layout->addLayout(grid);

	m_showTips = new QCheckBox(tr("Then show me the tips (keys, panels, tools)"), this);
	m_showTips->setChecked(true);
	layout->addWidget(m_showTips);

	adjustSize();
	setFixedSize(sizeHint());

	connect(this, &QDialog::finished, this, [this, parent](int result) {
		ConfigManager::inst()->setValue("ui", "welcomedone", "1");
		// Esc / close = "not now": no tips either
		if (result == QDialog::Accepted && m_showTips->isChecked()) { TipsDialog::open(parent); }
	});
}


void WelcomeDialog::showIfFirstStart(QWidget* parent)
{
	if (!DockLayout::instance()) { return; }
	if (ConfigManager::inst()->value("ui", "welcomedone") == "1")
	{
		// Not the first start: tips only if the user asked for them
		if (ConfigManager::inst()->value("ui", "tipsatstart") == "1") { TipsDialog::open(parent); }
		return;
	}
	auto dialog = new WelcomeDialog(parent);
	dialog->setAttribute(Qt::WA_DeleteOnClose);
	dialog->open();
}

} // namespace lmms::gui
