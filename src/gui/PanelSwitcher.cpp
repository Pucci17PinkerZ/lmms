/*
 * PanelSwitcher.cpp - [1] [2] [3] [4] buttons to show the main panels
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


#include "PanelSwitcher.h"

#include <QEvent>
#include <QHBoxLayout>
#include <QMdiSubWindow>
#include <QToolButton>

#include "DockLayout.h"
#include "embed.h"
#include "GuiApplication.h"
#include "MainWindow.h"
#include "MixerView.h"
#include "PatternEditor.h"
#include "PianoRoll.h"
#include "ShortcutManager.h"
#include "SongEditor.h"

namespace lmms::gui
{

namespace
{
struct Slot
{
	const char* icon;
	const char* name;
};

const Slot Slots[4] = {
	{"pattern_track_btn", QT_TRANSLATE_NOOP("PanelSwitcher", "Pattern Editor")},
	{"piano", QT_TRANSLATE_NOOP("PanelSwitcher", "Piano Roll")},
	{"mixer", QT_TRANSLATE_NOOP("PanelSwitcher", "Mixer")},
	{"songeditor", QT_TRANSLATE_NOOP("PanelSwitcher", "Song Editor")},
};
}


PanelSwitcher::PanelSwitcher(QWidget* parent) :
	QWidget(parent)
{
	setObjectName("panelSwitcher");
	auto layout = new QHBoxLayout(this);
	layout->setContentsMargins(4, 0, 8, 0);
	layout->setSpacing(2);

	for (int i = 0; i < 4; ++i)
	{
		auto b = new QToolButton(this);
		b->setObjectName("panelSwitcherButton");
		b->setCheckable(true);
		b->setAutoRaise(true);
		b->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
		b->setIcon(embed::getIconPixmap(Slots[i].icon));
		b->setText(QString::number(i + 1));
		b->setFocusPolicy(Qt::NoFocus);
		// FL: dragging something over a window button brings that window up
		b->setAcceptDrops(true);
		b->installEventFilter(this);
		b->setProperty("panelIndex", i);
		connect(b, &QToolButton::clicked, this, [this, i]() {
			ShortcutManager::inst()->trigger(QString("panel.%1").arg(i + 1));
			refresh();
		});
		layout->addWidget(b);
		m_buttons[i] = b;
	}

	updateTooltips();
	connect(ShortcutManager::inst(), &ShortcutManager::keysChanged, this, &PanelSwitcher::updateTooltips);

	// Cheap poll: panels can be closed from many places (tab close, menus, ...)
	connect(&m_timer, &QTimer::timeout, this, &PanelSwitcher::refresh);
	m_timer.start(200);
}


QWidget* PanelSwitcher::panelWidget(int index)
{
	GuiApplication* gui = getGUI();
	if (!gui) { return nullptr; }
	switch (index)
	{
		case 0: return gui->patternEditor();
		case 1: return gui->pianoRoll();
		case 2: return gui->mixerView();
		case 3: return gui->songEditor();
		default: return nullptr;
	}
}


bool PanelSwitcher::isShown(int index)
{
	QWidget* w = panelWidget(index);
	if (!w) { return false; }
	if (DockLayout::dockOf(w)) { return DockLayout::isPanelShown(w); }
	QWidget* win = w->parentWidget();
	return win && win->isVisible();
}


bool PanelSwitcher::eventFilter(QObject* watched, QEvent* event)
{
	if (event->type() == QEvent::DragEnter)
	{
		const int i = watched->property("panelIndex").toInt();
		if (!isShown(i)) { ShortcutManager::inst()->trigger(QString("panel.%1").arg(i + 1)); }
		event->ignore(); // nothing is dropped on the button itself
		return true;
	}
	return QWidget::eventFilter(watched, event);
}


void PanelSwitcher::refresh()
{
	for (int i = 0; i < 4; ++i)
	{
		m_buttons[i]->setChecked(isShown(i));
	}
}


void PanelSwitcher::updateTooltips()
{
	for (int i = 0; i < 4; ++i)
	{
		const QString keys = ShortcutManager::inst()->keysText(QString("panel.%1").arg(i + 1));
		const QString name = tr(Slots[i].name);
		m_buttons[i]->setToolTip(keys.isEmpty() ? name : QString("%1 (%2)").arg(name, keys));
	}
}

} // namespace lmms::gui
