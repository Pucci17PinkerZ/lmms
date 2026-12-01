/*
 * LayoutPage.cpp - settings page: choose the window layout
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
#include <QCheckBox>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QToolButton>
#include <QVBoxLayout>

#include "ConfigManager.h"
#include "DockLayout.h"
#include "FlSettingsDialog.h"
#include "MixerLink.h"

namespace lmms::gui
{

namespace
{

class LayoutPage : public QWidget
{
public:
	explicit LayoutPage(QWidget* parent) :
		QWidget(parent)
	{
		auto layout = new QVBoxLayout(this);
		layout->setContentsMargins(0, 0, 0, 0);
		auto title = new QLabel(tr("Layout"), this);
		title->setObjectName("settingsTitle");
		layout->addWidget(title);
		auto help = new QLabel(tr("Click a layout to use it now. Drag a panel tab to move it anywhere, "
			"or use Ctrl+Alt+arrows. Ctrl+Alt+L goes to the next layout."), this);
		help->setWordWrap(true);
		layout->addWidget(help);

		auto grid = new QGridLayout;
		auto group = new QButtonGroup(this);
		group->setExclusive(true);
		const QStringList ids = DockLayout::presetIds();
		DockLayout* dock = DockLayout::instance();
		for (int i = 0; i < ids.size(); ++i)
		{
			const QString id = ids[i];
			auto b = new QToolButton(this);
			b->setObjectName("layoutChoice");
			b->setCheckable(true);
			b->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
			b->setIconSize(QSize(220, 130));
			b->setIcon(QIcon(DockLayout::presetThumbnail(id, QSize(220, 130))));
			b->setText(DockLayout::presetName(id));
			b->setToolTip(DockLayout::presetDescription(id));
			b->setFixedSize(244, 166);
			b->setEnabled(dock != nullptr);
			b->setChecked(dock && dock->currentPreset() == id);
			group->addButton(b);
			grid->addWidget(b, i / 2, i % 2);
			connect(b, &QToolButton::clicked, this, [id]() {
				if (auto d = DockLayout::instance()) { d->applyPreset(id); }
			});
		}
		layout->addLayout(grid);

		auto save = new QPushButton(tr("Save the current layout as \"My layout\""), this);
		save->setEnabled(dock != nullptr);
		connect(save, &QPushButton::clicked, this, []() {
			if (auto d = DockLayout::instance()) { d->saveCustom(); }
		});
		layout->addWidget(save);

		auto docking = new QCheckBox(tr("Dockable panels (needs a restart)"), this);
		docking->setChecked(DockLayout::enabled());
		connect(docking, &QCheckBox::toggled, this, [](bool on) {
			ConfigManager::inst()->setValue("ui", "docking", on ? "1" : "0");
		});
		layout->addWidget(docking);

		auto link = new QCheckBox(tr("Instrument color and name follow to its mixer channel"), this);
		link->setChecked(MixerLink::enabled());
		connect(link, &QCheckBox::toggled, this, [](bool on) { MixerLink::setEnabled(on); });
		layout->addWidget(link);
		layout->addStretch();
	}
};

} // namespace


QWidget* createLayoutPage(QWidget* parent)
{
	return new LayoutPage(parent);
}

} // namespace lmms::gui
