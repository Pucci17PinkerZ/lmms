/*
 * EditToolStrip.cpp - FL Studio like tools panel for the editors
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


#include "EditToolStrip.h"

#include <QActionGroup>

#include "embed.h"

namespace lmms::gui
{

EditToolStrip::EditToolStrip(QWidget* parent, std::function<int()> currentMode) :
	QToolBar(parent),
	m_currentMode(std::move(currentMode)),
	m_group(new QActionGroup(this))
{
	setObjectName("editToolStrip");
	setWindowTitle(tr("Tools"));
	setOrientation(Qt::Vertical);
	setIconSize(QSize(20, 20));
	setMovable(false);
	setFloatable(false);
	m_group->setExclusive(true);

	connect(&m_timer, &QTimer::timeout, this, &EditToolStrip::refresh);
	m_timer.start(150);
}


void EditToolStrip::addTool(int mode, const QString& iconName, const QString& name,
	const QString& keys, std::function<void()> activate)
{
	QAction* a = addAction(embed::getIconPixmap(iconName.toStdString(), 20, 20),
		keys.isEmpty() ? name : QString("%1 (%2)").arg(name, keys));
	a->setCheckable(true);
	m_group->addAction(a);
	connect(a, &QAction::triggered, this, [activate]() { activate(); });
	m_tools.append({mode, a});
	refresh();
}


void EditToolStrip::addCommand(const QString& iconName, const QString& name, const QString& keys,
	std::function<void()> run)
{
	QAction* a = addAction(embed::getIconPixmap(iconName.toStdString(), 20, 20),
		keys.isEmpty() ? name : QString("%1 (%2)").arg(name, keys));
	connect(a, &QAction::triggered, this, [run]() { run(); });
}


void EditToolStrip::refresh()
{
	if (!isVisible() || !m_currentMode) { return; }
	const int mode = m_currentMode();
	for (const auto& [toolMode, action] : m_tools)
	{
		if (action->isChecked() != (toolMode == mode)) { action->setChecked(toolMode == mode); }
	}
}

} // namespace lmms::gui
