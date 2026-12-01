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
#include "KeyboardMode.h"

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
	connect(KeyboardMode::inst(), &KeyboardMode::changed, this, &EditToolStrip::updateLetters);
	m_timer.start(150);
}


void EditToolStrip::addTool(int mode, const QString& iconName, const QString& name,
	const QString& keys, std::function<void()> activate, QChar letter)
{
	QStringList allKeys;
	if (!letter.isNull()) { allKeys << QString(letter); }
	if (!keys.isEmpty()) { allKeys << keys; }
	QAction* a = addAction(embed::getIconPixmap(iconName.toStdString(), 20, 20),
		allKeys.isEmpty() ? name : QString("%1 (%2)").arg(name, allKeys.join(", ")));
	if (!letter.isNull()) { addLetter(letter, name, activate); }
	a->setCheckable(true);
	m_group->addAction(a);
	connect(a, &QAction::triggered, this, [activate]() { activate(); });
	m_tools.append({mode, a});
	refresh();
}


void EditToolStrip::addCommand(const QString& iconName, const QString& name, const QString& keys,
	std::function<void()> run, QChar letter)
{
	QStringList allKeys;
	if (!letter.isNull()) { allKeys << QString(letter); }
	if (!keys.isEmpty()) { allKeys << keys; }
	QAction* a = addAction(embed::getIconPixmap(iconName.toStdString(), 20, 20),
		allKeys.isEmpty() ? name : QString("%1 (%2)").arg(name, allKeys.join(", ")));
	if (!letter.isNull()) { addLetter(letter, name, run); }
	connect(a, &QAction::triggered, this, [run]() { run(); });
}


void EditToolStrip::addLetter(QChar letter, const QString& name, std::function<void()> run)
{
	// Lives on the editor window: works when the focus is anywhere inside it
	QWidget* window = parentWidget() ? parentWidget() : this;
	auto a = new QAction(name, window);
	a->setShortcut(QKeySequence(QString(letter)));
	a->setShortcutContext(Qt::WidgetWithChildrenShortcut);
	connect(a, &QAction::triggered, this, [run]() { run(); });
	window->addAction(a);
	m_letters.append(a);
	updateLetters();
}


void EditToolStrip::updateLetters()
{
	// Letters play notes while "typing keyboard = piano" is on
	const bool enabled = !KeyboardMode::inst()->typingToPiano();
	for (QAction* a : m_letters) { a->setEnabled(enabled); }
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
