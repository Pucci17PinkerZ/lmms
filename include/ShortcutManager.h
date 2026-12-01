/*
 * ShortcutManager.h - named actions with user-editable keyboard shortcuts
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

#ifndef LMMS_GUI_SHORTCUT_MANAGER_H
#define LMMS_GUI_SHORTCUT_MANAGER_H

#include <functional>

#include <QIcon>
#include <QKeySequence>
#include <QList>
#include <QObject>
#include <QPointer>

#include "lmms_export.h"

class QAction;
class QWidget;

namespace lmms::gui
{

//! One registry for the app actions: id, shown name, category, default keys.
//! User keys are saved in the config (section "shortcuts", one attribute per
//! changed action). The command palette and the settings page read it.
class LMMS_EXPORT ShortcutManager : public QObject
{
	Q_OBJECT
public:
	struct Entry
	{
		QString id;
		QString name;
		QString category;
		QKeySequence defaultKeys;
		QPointer<QAction> action;
	};

	static ShortcutManager* inst();

	//! Create an action owned by `owner`, run `fn` when triggered
	QAction* add(const QString& id, const QString& name, const QString& category,
		const QKeySequence& defaultKeys, QWidget* owner, std::function<void()> fn,
		const QIcon& icon = {});

	//! Take an existing action (e.g. a menu item) into the registry
	void registerAction(const QString& id, const QString& name, const QString& category,
		QAction* action, const QKeySequence& defaultKeys);

	QList<Entry> entries() const { return m_entries; }
	const Entry* entry(const QString& id) const;

	QKeySequence keys(const QString& id) const;
	//! Native text of the keys, e.g. "Ctrl+Tab" (empty if none)
	QString keysText(const QString& id) const;

	//! Change the keys of an action (empty = no shortcut) and save them
	void setKeys(const QString& id, const QKeySequence& keys);
	void resetToDefault(const QString& id);
	void resetAll();

	//! Id of another action using `keys`, or empty
	QString conflictWith(const QString& id, const QKeySequence& keys) const;

	//! Run an action by id. Returns false if unknown or disabled.
	bool trigger(const QString& id);

signals:
	void keysChanged(const QString& id);

private:
	ShortcutManager() = default;
	QKeySequence savedKeys(const QString& id, const QKeySequence& defaultKeys) const;
	int indexOf(const QString& id) const;

	QList<Entry> m_entries;
};

} // namespace lmms::gui

#endif // LMMS_GUI_SHORTCUT_MANAGER_H
