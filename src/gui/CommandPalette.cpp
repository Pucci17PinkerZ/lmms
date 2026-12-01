/*
 * CommandPalette.cpp - search and run any action (Ctrl+Tab)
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


#include "CommandPalette.h"

#include <algorithm>

#include <QAction>
#include <QApplication>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPainter>
#include <QPointer>
#include <QStyledItemDelegate>
#include <QTimer>
#include <QVBoxLayout>

#include "ShortcutManager.h"

namespace lmms::gui
{

namespace
{

constexpr int IdRole = Qt::UserRole;
constexpr int KeysRole = Qt::UserRole + 1;
constexpr int CategoryRole = Qt::UserRole + 2;

QPointer<CommandPalette> s_open;
QStringList s_recent; // last run actions first

//! Draws "Category  Name ............ Keys" on one line
class PaletteDelegate : public QStyledItemDelegate
{
public:
	using QStyledItemDelegate::QStyledItemDelegate;

	void paint(QPainter* p, const QStyleOptionViewItem& option, const QModelIndex& index) const override
	{
		QStyleOptionViewItem opt = option;
		initStyleOption(&opt, index);
		const QString keys = index.data(KeysRole).toString();
		const QString category = index.data(CategoryRole).toString();
		opt.text.clear();
		const QStyle* style = opt.widget ? opt.widget->style() : QApplication::style();
		style->drawControl(QStyle::CE_ItemViewItem, &opt, p, opt.widget); // background + icon

		const int iconSpace = opt.icon.isNull() ? 0 : opt.decorationSize.width() + 6;
		const QRect r = option.rect.adjusted(8 + iconSpace, 0, -8, 0);
		const QPalette& pal = option.palette;
		const bool selected = option.state & QStyle::State_Selected;
		p->save();

		// Category in dim text, then the name
		QFont f = option.font;
		p->setFont(f);
		const int catWidth = option.fontMetrics.horizontalAdvance(category + "  ");
		p->setPen(pal.color(QPalette::Disabled, QPalette::Text));
		p->drawText(r, Qt::AlignVCenter | Qt::AlignLeft, category);
		p->setPen(selected ? pal.color(QPalette::HighlightedText) : pal.color(QPalette::Text));
		p->drawText(r.adjusted(catWidth, 0, 0, 0), Qt::AlignVCenter | Qt::AlignLeft, index.data(Qt::DisplayRole).toString());

		// Keys on the right
		if (!keys.isEmpty())
		{
			p->setPen(pal.color(QPalette::Disabled, QPalette::Text));
			p->drawText(r, Qt::AlignVCenter | Qt::AlignRight, keys);
		}
		p->restore();
	}

	QSize sizeHint(const QStyleOptionViewItem& option, const QModelIndex& index) const override
	{
		QSize s = QStyledItemDelegate::sizeHint(option, index);
		s.setHeight(std::max(s.height(), 24));
		return s;
	}
};

} // namespace


CommandPalette::CommandPalette(QWidget* parent) :
	QDialog(parent, Qt::Popup | Qt::FramelessWindowHint)
{
	setObjectName("commandPalette");
	setAttribute(Qt::WA_DeleteOnClose);

	auto layout = new QVBoxLayout(this);
	layout->setContentsMargins(6, 6, 6, 6);
	layout->setSpacing(4);

	m_search = new QLineEdit(this);
	m_search->setObjectName("commandPaletteSearch");
	m_search->setPlaceholderText(tr("Type a command (window, save, layout, ...)"));
	m_search->installEventFilter(this);
	layout->addWidget(m_search);

	m_list = new QListWidget(this);
	m_list->setObjectName("commandPaletteList");
	m_list->setItemDelegate(new PaletteDelegate(m_list));
	m_list->setUniformItemSizes(true);
	m_list->setFocusPolicy(Qt::NoFocus);
	layout->addWidget(m_list);

	auto hint = new QLabel(tr("Enter: run   Up/Down: choose   Esc: close"), this);
	hint->setObjectName("commandPaletteHint");
	layout->addWidget(hint);

	connect(m_search, &QLineEdit::textChanged, this, &CommandPalette::fill);
	connect(m_list, &QListWidget::itemActivated, this, &CommandPalette::runCurrent);
	connect(m_list, &QListWidget::itemClicked, this, &CommandPalette::runCurrent);

	fill({});
}


void CommandPalette::open(QWidget* parent)
{
	if (s_open) { s_open->close(); return; } // Ctrl+Tab again closes it
	auto palette = new CommandPalette(parent);
	s_open = palette;

	// Centered, near the top of the main window, like VS Code
	const QRect area = parent->window()->geometry();
	const int w = std::min(620, area.width() - 40);
	palette->resize(w, 380);
	palette->move(area.x() + (area.width() - w) / 2, area.y() + 70);
	palette->show();
	palette->m_search->setFocus();
}


int CommandPalette::score(const QString& query, const QString& text)
{
	if (query.isEmpty()) { return 0; }
	const QString q = query.toLower();
	const QString t = text.toLower();

	// Whole query found as is: best, earlier is better
	const int found = t.indexOf(q);
	if (found >= 0) { return 1000 - found; }

	// Otherwise every letter in order; bonus when a letter starts a word
	int score = 0;
	int pos = 0;
	for (const QChar c : q)
	{
		if (c.isSpace()) { continue; }
		const int at = t.indexOf(c, pos);
		if (at < 0) { return -1; }
		const bool wordStart = at == 0 || !t[at - 1].isLetterOrNumber();
		score += wordStart ? 10 : (at == pos ? 5 : 1);
		pos = at + 1;
	}
	return score;
}


void CommandPalette::fill(const QString& query)
{
	struct Row
	{
		ShortcutManager::Entry e;
		int score;
	};
	std::vector<Row> rows;
	for (const auto& e : ShortcutManager::inst()->entries())
	{
		if (!e.action || !e.action->isEnabled()) { continue; }
		const int s = score(query, e.category + " " + e.name);
		if (s < 0) { continue; }
		// Recently used first when the query is empty
		const int recent = s_recent.indexOf(e.id);
		rows.push_back({e, s + (recent >= 0 ? 2000 - recent : 0)});
	}
	std::stable_sort(rows.begin(), rows.end(), [](const Row& a, const Row& b) { return a.score > b.score; });

	m_list->clear();
	for (const Row& r : rows)
	{
		auto item = new QListWidgetItem(r.e.name, m_list);
		item->setData(IdRole, r.e.id);
		item->setData(CategoryRole, r.e.category);
		item->setData(KeysRole, r.e.action->shortcut().toString(QKeySequence::NativeText));
		if (!r.e.action->icon().isNull()) { item->setIcon(r.e.action->icon()); }
	}
	if (m_list->count() > 0) { m_list->setCurrentRow(0); }
}


void CommandPalette::runCurrent()
{
	QListWidgetItem* item = m_list->currentItem();
	if (!item) { return; }
	const QString id = item->data(IdRole).toString();
	s_recent.removeAll(id);
	s_recent.prepend(id);
	while (s_recent.size() > 8) { s_recent.removeLast(); }
	close();
	// Run after the popup is gone, so the action gets the right focus
	QTimer::singleShot(0, [id]() { ShortcutManager::inst()->trigger(id); });
}


bool CommandPalette::eventFilter(QObject* watched, QEvent* event)
{
	if (watched == m_search && event->type() == QEvent::KeyPress)
	{
		auto ke = static_cast<QKeyEvent*>(event);
		const int row = m_list->currentRow();
		switch (ke->key())
		{
			case Qt::Key_Down:
				m_list->setCurrentRow(std::min(row + 1, m_list->count() - 1));
				return true;
			case Qt::Key_Up:
				m_list->setCurrentRow(std::max(row - 1, 0));
				return true;
			case Qt::Key_Return:
			case Qt::Key_Enter:
				runCurrent();
				return true;
			case Qt::Key_Escape:
				close();
				return true;
			case Qt::Key_Tab:
				// Ctrl+Tab while open: close (toggle)
				if (ke->modifiers() & Qt::ControlModifier) { close(); return true; }
				break;
			default:
				break;
		}
	}
	return QDialog::eventFilter(watched, event);
}

} // namespace lmms::gui
