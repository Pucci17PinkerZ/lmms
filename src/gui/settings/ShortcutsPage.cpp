/*
 * ShortcutsPage.cpp - settings page: list and change keyboard shortcuts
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


#include <QAction>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QKeySequenceEdit>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTreeWidget>
#include <QVBoxLayout>

#include "CommandPalette.h"
#include "FlSettingsDialog.h"
#include "ShortcutManager.h"

namespace lmms::gui
{

namespace
{

constexpr int IdRole = Qt::UserRole;

class ShortcutsPage : public QWidget
{
public:
	explicit ShortcutsPage(QWidget* parent) :
		QWidget(parent)
	{
		auto layout = new QVBoxLayout(this);
		layout->setContentsMargins(0, 0, 0, 0);

		auto title = new QLabel(tr("Keyboard shortcuts"), this);
		title->setObjectName("settingsTitle");
		layout->addWidget(title);
		auto help = new QLabel(tr("Pick an action, press the new keys, then Apply. "
			"Ctrl+Tab opens the command palette from anywhere."), this);
		help->setWordWrap(true);
		layout->addWidget(help);

		m_filter = new QLineEdit(this);
		m_filter->setPlaceholderText(tr("Search an action or a key..."));
		m_filter->setClearButtonEnabled(true);
		layout->addWidget(m_filter);

		m_tree = new QTreeWidget(this);
		m_tree->setColumnCount(3);
		m_tree->setHeaderLabels({tr("Action"), tr("Category"), tr("Keys")});
		m_tree->setRootIsDecorated(false);
		m_tree->setAlternatingRowColors(true);
		m_tree->header()->setSectionResizeMode(0, QHeaderView::Stretch);
		m_tree->header()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
		m_tree->header()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
		layout->addWidget(m_tree, 1);

		auto editRow = new QHBoxLayout;
		m_edit = new QKeySequenceEdit(this);
		auto apply = new QPushButton(tr("Apply"), this);
		auto clear = new QPushButton(tr("No shortcut"), this);
		auto def = new QPushButton(tr("Default"), this);
		auto all = new QPushButton(tr("Reset all"), this);
		editRow->addWidget(new QLabel(tr("New keys:"), this));
		editRow->addWidget(m_edit, 1);
		editRow->addWidget(apply);
		editRow->addWidget(clear);
		editRow->addWidget(def);
		editRow->addSpacing(16);
		editRow->addWidget(all);
		layout->addLayout(editRow);

		connect(m_filter, &QLineEdit::textChanged, this, [this]() { fill(); });
		connect(m_tree, &QTreeWidget::currentItemChanged, this, [this]() {
			m_edit->setKeySequence(ShortcutManager::inst()->keys(currentId()));
		});
		connect(apply, &QPushButton::clicked, this, [this]() { assign(m_edit->keySequence()); });
		connect(clear, &QPushButton::clicked, this, [this]() { assign({}); });
		connect(def, &QPushButton::clicked, this, [this]() {
			ShortcutManager::inst()->resetToDefault(currentId());
			fill();
		});
		connect(all, &QPushButton::clicked, this, [this]() {
			if (QMessageBox::question(this, tr("Reset all shortcuts"),
				tr("Put every shortcut back to its default keys?")) == QMessageBox::Yes)
			{
				ShortcutManager::inst()->resetAll();
				fill();
			}
		});
		fill();
	}

private:
	QString currentId() const
	{
		auto item = m_tree->currentItem();
		return item ? item->data(0, IdRole).toString() : QString();
	}

	void fill()
	{
		const QString keep = currentId();
		const QString query = m_filter->text();
		m_tree->clear();
		for (const auto& e : ShortcutManager::inst()->entries())
		{
			if (!e.action) { continue; }
			const QString keys = e.action->shortcut().toString(QKeySequence::NativeText);
			if (!query.isEmpty() && CommandPalette::score(query, e.category + " " + e.name + " " + keys) < 0)
			{
				continue;
			}
			auto item = new QTreeWidgetItem(m_tree, {e.name, e.category, keys});
			item->setData(0, IdRole, e.id);
			if (!e.action->icon().isNull()) { item->setIcon(0, e.action->icon()); }
			// Changed keys in bold
			if (e.action->shortcut() != e.defaultKeys)
			{
				QFont f = item->font(2);
				f.setBold(true);
				item->setFont(2, f);
			}
			if (e.id == keep) { m_tree->setCurrentItem(item); }
		}
	}

	void assign(const QKeySequence& keys)
	{
		const QString id = currentId();
		if (id.isEmpty()) { return; }
		auto sm = ShortcutManager::inst();
		const QString other = sm->conflictWith(id, keys);
		if (!other.isEmpty())
		{
			const auto e = sm->entry(other);
			const auto answer = QMessageBox::question(this, tr("Keys already used"),
				tr("%1 is already used by \"%2\". Take it from that action?")
					.arg(keys.toString(QKeySequence::NativeText), e ? e->name : other));
			if (answer != QMessageBox::Yes) { return; }
			sm->setKeys(other, {});
		}
		sm->setKeys(id, keys);
		fill();
	}

	QLineEdit* m_filter;
	QTreeWidget* m_tree;
	QKeySequenceEdit* m_edit;
};

} // namespace


QWidget* createShortcutsPage(QWidget* parent)
{
	return new ShortcutsPage(parent);
}

} // namespace lmms::gui
