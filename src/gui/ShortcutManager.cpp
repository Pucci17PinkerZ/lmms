/*
 * ShortcutManager.cpp - named actions with user-editable keyboard shortcuts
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

#include "ShortcutManager.h"

#include <QAction>
#include <QWidget>

#include "ConfigManager.h"

namespace lmms::gui
{

namespace
{
constexpr const char* Section = "shortcuts";
constexpr const char* NoKeys = "none"; // saved value for "no shortcut"
}


ShortcutManager* ShortcutManager::inst()
{
	static ShortcutManager s_inst;
	return &s_inst;
}


QAction* ShortcutManager::add(const QString& id, const QString& name, const QString& category,
	const QKeySequence& defaultKeys, QWidget* owner, std::function<void()> fn, const QIcon& icon)
{
	auto action = new QAction(icon, name, owner);
	connect(action, &QAction::triggered, owner, [fn]() { fn(); });
	owner->addAction(action);
	registerAction(id, name, category, action, defaultKeys);
	return action;
}


void ShortcutManager::registerAction(const QString& id, const QString& name, const QString& category,
	QAction* action, const QKeySequence& defaultKeys)
{
	// Works from every window of the app (floating panels too)
	action->setShortcutContext(Qt::ApplicationShortcut);
	action->setShortcut(savedKeys(id, defaultKeys));

	const int i = indexOf(id);
	Entry e{id, name, category, defaultKeys, action};
	if (i >= 0) { m_entries[i] = e; }
	else { m_entries.append(e); }
}


const ShortcutManager::Entry* ShortcutManager::entry(const QString& id) const
{
	const int i = indexOf(id);
	return i >= 0 ? &m_entries[i] : nullptr;
}


QKeySequence ShortcutManager::keys(const QString& id) const
{
	const Entry* e = entry(id);
	return (e && e->action) ? e->action->shortcut() : QKeySequence{};
}


QString ShortcutManager::keysText(const QString& id) const
{
	return keys(id).toString(QKeySequence::NativeText);
}


void ShortcutManager::setKeys(const QString& id, const QKeySequence& keys)
{
	const int i = indexOf(id);
	if (i < 0) { return; }
	Entry& e = m_entries[i];
	if (e.action) { e.action->setShortcut(keys); }

	// Only changed actions are saved; the default needs no line in the config
	const QString text = keys.isEmpty() ? QString(NoKeys) : keys.toString(QKeySequence::PortableText);
	if (keys == e.defaultKeys) { ConfigManager::inst()->deleteValue(Section, id); }
	else { ConfigManager::inst()->setValue(Section, id, text); }
	emit keysChanged(id);
}


void ShortcutManager::resetToDefault(const QString& id)
{
	if (const Entry* e = entry(id)) { setKeys(id, e->defaultKeys); }
}


void ShortcutManager::resetAll()
{
	for (const Entry& e : m_entries) { setKeys(e.id, e.defaultKeys); }
}


QString ShortcutManager::conflictWith(const QString& id, const QKeySequence& keys) const
{
	if (keys.isEmpty()) { return {}; }
	for (const Entry& e : m_entries)
	{
		if (e.id != id && e.action && e.action->shortcut() == keys) { return e.id; }
	}
	return {};
}


bool ShortcutManager::trigger(const QString& id)
{
	const Entry* e = entry(id);
	if (!e || !e->action || !e->action->isEnabled()) { return false; }
	e->action->trigger();
	return true;
}


QKeySequence ShortcutManager::savedKeys(const QString& id, const QKeySequence& defaultKeys) const
{
	const QString saved = ConfigManager::inst()->value(Section, id);
	if (saved.isEmpty()) { return defaultKeys; }
	if (saved == NoKeys) { return {}; }
	return QKeySequence(saved, QKeySequence::PortableText);
}


int ShortcutManager::indexOf(const QString& id) const
{
	for (int i = 0; i < m_entries.size(); ++i)
	{
		if (m_entries[i].id == id) { return i; }
	}
	return -1;
}

} // namespace lmms::gui
