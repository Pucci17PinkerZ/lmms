/*
 * BrowserTree.cpp - the side bar browsers as one collapsible tree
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


#include "BrowserTree.h"

#include <QLineEdit>
#include <QPainter>
#include <QToolButton>
#include <QVBoxLayout>

#include "ConfigManager.h"
#include "embed.h"
#include "SideBarWidget.h"

namespace lmms::gui
{

namespace
{

//! Icon of a theme, or nothing if the theme does not have it
QPixmap themePixmap(const QString& name)
{
	QPixmap pm = embed::getIconPixmap(name.toStdString(), 16, 16);
	return pm.width() > 1 ? pm : QPixmap();
}

//! Chevron + category icon side by side, as one icon for the header button
QIcon headerIcon(const QString& iconName, bool open, const QPixmap& fallback)
{
	QPixmap chevron = themePixmap(open ? "tree_open" : "tree_closed");
	QPixmap icon = themePixmap(iconName);
	if (icon.isNull()) { icon = fallback; }

	const qreal dpr = std::max(chevron.isNull() ? 1.0 : chevron.devicePixelRatio(), 1.0);
	QPixmap out(QSize(38, 16) * dpr);
	out.setDevicePixelRatio(dpr);
	out.fill(Qt::transparent);
	QPainter p(&out);
	if (!chevron.isNull()) { p.drawPixmap(QRect(0, 0, 16, 16), chevron); }
	if (!icon.isNull()) { p.drawPixmap(QRect(20, 0, 16, 16), icon); }
	return QIcon(out);
}

} // namespace


BrowserTree::BrowserTree(QWidget* parent) :
	QWidget(parent)
{
	setObjectName("browserTree");
	m_layout = new QVBoxLayout(this);
	m_layout->setContentsMargins(0, 2, 0, 0);
	m_layout->setSpacing(0);
	m_layout->addStretch(); // keeps closed rows at the top; removed while a row is open
}


void BrowserTree::addSection(SideBarWidget* content, const QString& iconName)
{
	const int index = m_sections.size();

	auto header = new QToolButton(this);
	header->setObjectName("browserTreeHeader");
	header->setText(content->title());
	header->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
	header->setIconSize(QSize(38, 16));
	header->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
	header->setCheckable(true);
	header->setAutoRaise(true);
	header->setFocusPolicy(Qt::TabFocus);
	connect(header, &QToolButton::toggled, this, [this, index](bool on) { setOpen(index, on); });

	content->setParent(this);
	content->setHeaderVisible(false);
	content->setMinimumWidth(0);
	content->setContentsMargins(14, 0, 0, 4); // indent under its row, like a tree
	content->hide();

	// Before the stretch item (last)
	m_layout->insertWidget(m_layout->count() - 1, header);
	m_layout->insertWidget(m_layout->count() - 1, content, 1);

	m_sections.append({header, content, iconName});
	updateHeader(index);
}


void BrowserTree::setOpen(int index, bool open)
{
	if (index < 0 || index >= m_sections.size()) { return; }
	Section& s = m_sections[index];
	s.content->setVisible(open);
	if (s.header->isChecked() != open)
	{
		const QSignalBlocker block(s.header);
		s.header->setChecked(open);
	}
	updateHeader(index);

	// With an open row, it takes the free height; otherwise rows stay at the top
	bool anyOpen = false;
	for (const Section& sec : m_sections) { anyOpen = anyOpen || sec.content->isVisibleTo(this); }
	if (auto stretch = m_layout->itemAt(m_layout->count() - 1); stretch && stretch->spacerItem())
	{
		stretch->spacerItem()->changeSize(0, 0, QSizePolicy::Minimum,
			anyOpen ? QSizePolicy::Fixed : QSizePolicy::Expanding);
		m_layout->invalidate();
	}
	saveOpenSections();
}


void BrowserTree::focusSearch()
{
	int open = -1;
	for (int i = 0; i < m_sections.size() && open < 0; ++i)
	{
		if (isOpen(i) && m_sections[i].content->findChild<QLineEdit*>()) { open = i; }
	}
	if (open < 0)
	{
		// Samples: the most searched place
		for (int i = 0; i < m_sections.size(); ++i)
		{
			if (m_sections[i].iconName == "tree_samples") { open = i; break; }
		}
		if (open < 0) { return; }
		setOpen(open, true);
	}
	if (auto edit = m_sections[open].content->findChild<QLineEdit*>())
	{
		edit->setFocus();
		edit->selectAll();
	}
}


bool BrowserTree::isOpen(int index) const
{
	return index >= 0 && index < m_sections.size() && m_sections[index].header->isChecked();
}


void BrowserTree::updateHeader(int index)
{
	Section& s = m_sections[index];
	s.header->setIcon(headerIcon(s.iconName, s.header->isChecked(), s.content->icon()
		.transformed(QTransform().rotate(-90)))); // side bar icons are stored rotated
}


void BrowserTree::restoreOpenSections()
{
	// Default: current project (0) and samples (4) open
	const QString saved = ConfigManager::inst()->value("ui", "browseropen2", "0,4");
	const QStringList open = saved.split(',', Qt::SkipEmptyParts);
	for (int i = 0; i < m_sections.size(); ++i)
	{
		setOpen(i, open.contains(QString::number(i)));
	}
}


void BrowserTree::saveOpenSections() const
{
	QStringList open;
	for (int i = 0; i < m_sections.size(); ++i)
	{
		if (m_sections[i].header->isChecked()) { open << QString::number(i); }
	}
	// "2": the project row was added first (fl-v1.0.0), old indexes are not valid
	ConfigManager::inst()->setValue("ui", "browseropen2", open.join(','));
}

} // namespace lmms::gui
