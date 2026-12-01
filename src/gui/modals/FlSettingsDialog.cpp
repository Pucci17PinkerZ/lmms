/*
 * FlSettingsDialog.cpp - fork settings: theme, shortcuts, size, controls, layout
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


#include "FlSettingsDialog.h"

#include <QDialogButtonBox>
#include <QHBoxLayout>
#include <QListWidget>
#include <QPointer>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>

#include "embed.h"

namespace lmms::gui
{

namespace
{
QPointer<FlSettingsDialog> s_dialog;
}


FlSettingsDialog::FlSettingsDialog(QWidget* parent) :
	QDialog(parent)
{
	setObjectName("flSettingsDialog");
	setWindowTitle(tr("Settings"));
	setAttribute(Qt::WA_DeleteOnClose);
	resize(760, 520);

	auto layout = new QVBoxLayout(this);
	auto body = new QHBoxLayout;
	layout->addLayout(body, 1);

	m_nav = new QListWidget(this);
	m_nav->setObjectName("flSettingsNav");
	m_nav->setFixedWidth(170);
	m_nav->setIconSize(QSize(16, 16));
	body->addWidget(m_nav);

	m_pages = new QStackedWidget(this);
	body->addWidget(m_pages, 1);

	const struct { const char* icon; QString name; QWidget* (*make)(QWidget*); } pages[] = {
		{"colorize", tr("Theme"), &createThemePage},
		{"edit_rename", tr("Keyboard shortcuts"), &createShortcutsPage},
		{"zoom", tr("Interface size"), &createSizePage},
		{"master_volume", tr("Knobs and faders"), &createControlsPage},
		{"songeditor", tr("Layout"), &createLayoutPage},
	};
	for (const auto& p : pages)
	{
		new QListWidgetItem(QIcon(embed::getIconPixmap(p.icon)), p.name, m_nav);
		m_pages->addWidget(p.make(m_pages));
	}
	connect(m_nav, &QListWidget::currentRowChanged, m_pages, &QStackedWidget::setCurrentIndex);

	auto buttons = new QDialogButtonBox(QDialogButtonBox::Close, this);
	connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::close);
	layout->addWidget(buttons);

	m_nav->setCurrentRow(0);
}


void FlSettingsDialog::open(QWidget* parent, Page page)
{
	if (!s_dialog) { s_dialog = new FlSettingsDialog(parent); }
	s_dialog->showPage(page);
	s_dialog->show();
	s_dialog->raise();
	s_dialog->activateWindow();
}


void FlSettingsDialog::showPage(Page page)
{
	m_nav->setCurrentRow(static_cast<int>(page));
}

} // namespace lmms::gui
