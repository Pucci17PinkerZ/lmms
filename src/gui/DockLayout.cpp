/*
 * DockLayout.cpp - dockable panels (VS Code like) for the main window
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

#include "DockLayout.h"

#include <algorithm>

#include <QApplication>
#include <QIcon>
#include <QPainter>
#include <QPalette>
#include <QEvent>
#include <QPointer>
#include <QTimer>

#include <DockAreaWidget.h>
#include <DockManager.h>
#include <DockSplitter.h>
#include <DockWidget.h>

#include "ConfigManager.h"

namespace lmms::gui
{

namespace
{

DockLayout* s_instance = nullptr;

// Presets: id, shown name, one line description
struct PresetInfo
{
	const char* id;
	const char* name;
	const char* description;
};

const PresetInfo Presets[] = {
	{"hjkl", QT_TRANSLATE_NOOP("DockLayout", "HJKL"),
		QT_TRANSLATE_NOOP("DockLayout", "Browser left, playlist center, editor right, mixer at the bottom")},
	{"fl", QT_TRANSLATE_NOOP("DockLayout", "FL classic"),
		QT_TRANSLATE_NOOP("DockLayout", "Pattern editor next to the playlist, piano roll and mixer at the bottom")},
	{"compose", QT_TRANSLATE_NOOP("DockLayout", "Compose"),
		QT_TRANSLATE_NOOP("DockLayout", "Big piano roll on the right, mixer hidden")},
	{"mix", QT_TRANSLATE_NOOP("DockLayout", "Mix"),
		QT_TRANSLATE_NOOP("DockLayout", "Big mixer at the bottom, editors hidden")},
};

} // namespace


DockLayout::DockLayout(QWidget* parent) :
	QObject(parent)
{
	using ads::CDockManager;
	CDockManager::setConfigFlags(CDockManager::DefaultOpaqueConfig);
	CDockManager::setConfigFlag(CDockManager::FocusHighlighting, true);
	CDockManager::setConfigFlag(CDockManager::DockAreaHasCloseButton, false);
	CDockManager::setConfigFlag(CDockManager::AllTabsHaveCloseButton, true);
	CDockManager::setConfigFlag(CDockManager::DockAreaHasTabsMenuButton, true);
	CDockManager::setConfigFlag(CDockManager::DockAreaDynamicTabsMenuButtonVisibility, true);
	CDockManager::setConfigFlag(CDockManager::MiddleMouseButtonClosesTab, true);
	CDockManager::setConfigFlag(CDockManager::FloatingContainerHasWidgetTitle, true);
	CDockManager::setConfigFlag(CDockManager::EqualSplitOnInsertion, true);
	// Colors come from the LMMS theme (style.css), not from ADS defaults
	CDockManager::setConfigFlag(CDockManager::DisableStylesheet, true);

	m_manager = new CDockManager(parent);
	m_manager->setObjectName("dockManager");
	m_manager->installEventFilter(this);
	s_instance = this;
}


bool DockLayout::eventFilter(QObject* watched, QEvent* event)
{
	// Preset sizes are in percent of the window: redo them while it grows
	if (watched == m_manager && event->type() == QEvent::Show) { m_sizingClock.start(); }
	if (watched == m_manager && event->type() == QEvent::Resize && m_sizing
		&& m_sizingClock.isValid() && m_sizingClock.elapsed() < 10000)
	{
		QTimer::singleShot(0, this, [this]() { if (m_sizing) { m_sizing(); } });
	}
	return QObject::eventFilter(watched, event);
}


DockLayout::~DockLayout()
{
	if (s_instance == this) { s_instance = nullptr; }
}


bool DockLayout::enabled()
{
	return ConfigManager::inst()->value("ui", "docking", "1") != "0";
}


DockLayout* DockLayout::instance()
{
	return s_instance;
}


QWidget* DockLayout::widget() const
{
	return m_manager;
}


void DockLayout::setCentral(QWidget* w)
{
	m_central = new ads::CDockWidget(m_manager, tr("Workspace"));
	m_central->setObjectName("workspace");
	m_central->setWidget(w, ads::CDockWidget::ForceNoScrollArea);
	m_central->setFeature(ads::CDockWidget::NoTab, true);
	m_manager->setCentralWidget(m_central);
}


ads::CDockWidget* DockLayout::addPanel(QWidget* w, const QString& id, const QString& title, const QPixmap& icon)
{
	auto dock = new ads::CDockWidget(m_manager, title);
	dock->setObjectName(id);
	dock->setWidget(w, ads::CDockWidget::ForceNoScrollArea);
	if (!icon.isNull()) { dock->setIcon(QIcon(icon)); }
	// Closing a panel only hides it (it can always come back)
	dock->setFeature(ads::CDockWidget::DockWidgetDeleteOnClose, false);
	dock->setFeature(ads::CDockWidget::DockWidgetForceCloseWithArea, false);
	// Short tab name; the full window title (e.g. the clip name) as tooltip
	dock->setTabToolTip(w->windowTitle());
	connect(w, &QWidget::windowTitleChanged, dock, [dock](const QString& t) { dock->setTabToolTip(t); });
	m_panels.insert(id, dock);
	// Parked on the right until a preset places it
	m_manager->addDockWidget(ads::RightDockWidgetArea, dock);
	return dock;
}


ads::CDockWidget* DockLayout::panel(const QString& id) const
{
	return m_panels.value(id, nullptr);
}


ads::CDockWidget* DockLayout::dockOf(const QWidget* w)
{
	return w ? qobject_cast<ads::CDockWidget*>(w->parentWidget()) : nullptr;
}


void DockLayout::showPanel(QWidget* w)
{
	auto dock = dockOf(w);
	if (!dock) { return; }
	if (dock->isClosed()) { dock->toggleView(true); }
	dock->setAsCurrentTab();
	dock->raise();
	w->show();
	if (!w->isEnabled()) { return; }
	// Editor windows do not take the focus themselves: give it to their
	// first child that does (so "press again to hide" knows it is focused)
	if (w->focusPolicy() != Qt::NoFocus) { w->setFocus(); return; }
	for (QWidget* child : w->findChildren<QWidget*>())
	{
		if ((child->focusPolicy() & Qt::StrongFocus) == Qt::StrongFocus && child->isVisibleTo(w))
		{
			child->setFocus();
			return;
		}
	}
}


void DockLayout::hidePanel(QWidget* w)
{
	if (auto dock = dockOf(w)) { dock->toggleView(false); }
}


bool DockLayout::isPanelShown(const QWidget* w)
{
	auto dock = dockOf(w);
	return dock && !dock->isClosed() && dock->isCurrentTab();
}


QStringList DockLayout::presetIds()
{
	QStringList ids;
	for (const auto& p : Presets) { ids << p.id; }
	// The user's own layout (FL "Save custom layout"), once saved
	if (!ConfigManager::inst()->value("ui", "dockcustom").isEmpty()) { ids << "custom"; }
	return ids;
}


void DockLayout::saveCustom()
{
	const QByteArray state = m_manager->saveState().toBase64();
	ConfigManager::inst()->setValue("ui", "dockcustom", QString::fromLatin1(state));
	m_currentPreset = "custom";
	ConfigManager::inst()->setValue("ui", "dockpreset", "custom");
	emit presetChanged("custom");
}


QString DockLayout::presetName(const QString& id)
{
	for (const auto& p : Presets)
	{
		if (id == p.id) { return tr(p.name); }
	}
	if (id == "custom") { return tr("My layout"); }
	return id;
}


QString DockLayout::presetDescription(const QString& id)
{
	for (const auto& p : Presets)
	{
		if (id == p.id) { return tr(p.description); }
	}
	if (id == "custom") { return tr("The layout you saved"); }
	return {};
}


QPixmap DockLayout::presetThumbnail(const QString& id, const QSize& size)
{
	struct Box
	{
		double x, y, w, h;
		const char* name;
		bool accent;
	};
	// Same proportions as applyPreset() (roughly)
	QList<Box> boxes;
	if (id == "custom" && s_instance)
	{
		// The real window, small
		return s_instance->m_manager->grab().scaled(size, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
	}
	if (id == "fl")
	{
		boxes = {{0, 0, .18, 1, "Browser", false}, {.18, 0, .25, .65, "Pattern", true},
			{.43, 0, .57, .65, "Playlist", false}, {.18, .65, .82, .35, "Mixer", false}};
	}
	else if (id == "compose")
	{
		boxes = {{0, 0, .18, 1, "Browser", false}, {.18, 0, .3, 1, "Playlist", false},
			{.48, 0, .52, 1, "Piano Roll", true}};
	}
	else if (id == "mix")
	{
		boxes = {{0, 0, .18, 1, "Browser", false}, {.18, 0, .82, .4, "Playlist", false},
			{.18, .4, .82, .6, "Mixer", true}};
	}
	else
	{
		boxes = {{0, 0, .18, 1, "Browser", false}, {.18, 0, .47, .64, "Playlist", false},
			{.65, 0, .35, .64, "Editor", true}, {.18, .64, .82, .36, "Mixer", false}};
	}

	QPixmap pix(size);
	const QPalette pal = QApplication::palette();
	pix.fill(pal.color(QPalette::Window).darker(130));
	QPainter p(&pix);
	p.setRenderHint(QPainter::Antialiasing);
	QFont f = p.font();
	f.setPixelSize(std::max(8, size.height() / 13));
	p.setFont(f);
	const double W = size.width() - 4;
	const double H = size.height() - 4;
	for (const Box& b : boxes)
	{
		const QRectF r(2 + b.x * W + 1, 2 + b.y * H + 1, b.w * W - 2, b.h * H - 2);
		QColor fill = b.accent ? pal.color(QPalette::Highlight) : pal.color(QPalette::Button);
		p.setPen(Qt::NoPen);
		p.setBrush(fill);
		p.drawRoundedRect(r, 2, 2);
		p.setPen(b.accent ? pal.color(QPalette::HighlightedText) : pal.color(QPalette::ButtonText));
		const QString name = tr(b.name);
		if (p.fontMetrics().horizontalAdvance(name) > r.width() - 4 && r.height() > r.width())
		{
			// Narrow column: write the name vertically
			p.save();
			p.translate(r.center());
			p.rotate(-90);
			p.drawText(QRectF(-r.height() / 2, -r.width() / 2, r.height(), r.width()), Qt::AlignCenter, name);
			p.restore();
		}
		else
		{
			p.drawText(r, Qt::AlignCenter | Qt::TextWordWrap, name);
		}
	}
	return pix;
}


void DockLayout::applyPreset(const QString& idIn)
{
	if (idIn == "custom")
	{
		const QString saved = ConfigManager::inst()->value("ui", "dockcustom");
		if (!saved.isEmpty() && m_manager->restoreState(QByteArray::fromBase64(saved.toLatin1())))
		{
			m_currentPreset = "custom";
			ConfigManager::inst()->setValue("ui", "dockpreset", "custom");
			emit presetChanged("custom");
			return;
		}
	}
	const QString id = presetIds().contains(idIn) && idIn != "custom" ? idIn : QString("hjkl");
	auto browser = panel(Browser);
	auto pattern = panel(PatternEditor);
	auto piano = panel(PianoRoll);
	auto automation = panel(Automation);
	auto mixer = panel(Mixer);
	if (!browser || !pattern || !piano || !automation || !mixer || !m_central) { return; }

	// Every panel back in the main window and open, then placed again
	for (auto dock : m_panels)
	{
		if (dock->isFloating() || dock->isAutoHide()) { m_manager->addDockWidget(ads::RightDockWidgetArea, dock); }
		dock->toggleView(true);
	}

	using namespace ads;
	CDockAreaWidget* centralArea = m_central->dockAreaWidget();

	CDockAreaWidget* left = nullptr;
	CDockAreaWidget* side = nullptr;   // area next to the playlist
	CDockAreaWidget* bottom = nullptr; // area under playlist (and side)
	int sidePercent = 40;
	int bottomPercent = 33;
	int sidePx = 0;

	if (id == "fl")
	{
		// Mixer under everything right of the browser, pattern editor left of the playlist
		bottom = m_manager->addDockWidget(BottomDockWidgetArea, mixer);
		m_manager->addDockWidgetTabToArea(piano, bottom);
		m_manager->addDockWidgetTabToArea(automation, bottom);
		side = m_manager->addDockWidget(LeftDockWidgetArea, pattern, centralArea);
		left = m_manager->addDockWidget(LeftDockWidgetArea, browser);
		mixer->setAsCurrentTab();
		sidePercent = 30;
	}
	else if (id == "compose")
	{
		bottom = m_manager->addDockWidget(BottomDockWidgetArea, mixer);
		side = m_manager->addDockWidget(RightDockWidgetArea, piano, centralArea);
		m_manager->addDockWidgetTabToArea(pattern, side);
		m_manager->addDockWidgetTabToArea(automation, side);
		left = m_manager->addDockWidget(LeftDockWidgetArea, browser);
		piano->setAsCurrentTab();
		mixer->toggleView(false);
		sidePercent = 65;
	}
	else if (id == "mix")
	{
		bottom = m_manager->addDockWidget(BottomDockWidgetArea, mixer);
		side = m_manager->addDockWidget(RightDockWidgetArea, pattern, centralArea);
		m_manager->addDockWidgetTabToArea(piano, side);
		m_manager->addDockWidgetTabToArea(automation, side);
		left = m_manager->addDockWidget(LeftDockWidgetArea, browser);
		pattern->toggleView(false);
		piano->toggleView(false);
		automation->toggleView(false);
		bottomPercent = 60;
	}
	else // "hjkl": the HJKL.md mock-up
	{
		bottom = m_manager->addDockWidget(BottomDockWidgetArea, mixer);
		side = m_manager->addDockWidget(RightDockWidgetArea, pattern, centralArea);
		m_manager->addDockWidgetTabToArea(piano, side);
		m_manager->addDockWidgetTabToArea(automation, side);
		left = m_manager->addDockWidget(LeftDockWidgetArea, browser);
		pattern->setAsCurrentTab();
		// Wide enough for 16 steps when the window allows it
		sidePx = std::max(pattern->widget()->sizeHint().width() + 8, 680);
	}

	m_currentPreset = id;
	ConfigManager::inst()->setValue("ui", "dockpreset", id);

	// Splitter sizes need real geometry: do it once the layout settled
	// The mixer needs its faders fully visible: at least its own height
	const int mixerPx = mixer->widget()->minimumSizeHint().height() + 32;
	// Areas can be deleted later (panels dragged away): keep guarded pointers
	QPointer<ads::CDockAreaWidget> l = left, sd = side, b = bottom;
	m_sizing = [this, l, sd, b, sidePercent, bottomPercent, mixerPx, sidePx]() {
		setSizes(l, 16, 220);
		setSizes(sd, sidePercent, sidePx);
		setSizes(b, bottomPercent, mixerPx);
	};
	// Run now, and again while the main window is still growing (startup)
	m_sizingClock.start();
	QTimer::singleShot(0, this, [this]() { if (m_sizing) { m_sizing(); } });

	emit presetChanged(id);
}


void DockLayout::nextPreset()
{
	const QStringList ids = presetIds();
	const int i = ids.indexOf(m_currentPreset);
	applyPreset(ids.at((i + 1) % ids.size()));
}


void DockLayout::setSizes(ads::CDockAreaWidget* area, int percent, int minPx)
{
	if (!area) { return; }
	auto splitter = area->parentSplitter();
	if (!splitter || splitter->count() < 2) { return; }

	QList<int> sizes = splitter->sizes();
	int total = 0;
	for (int s : sizes) { total += s; }
	if (total <= 0) { return; }

	const int index = splitter->indexOf(area);
	if (index < 0) { return; }

	// Give `percent` to the area, share the rest like before between the others
	const int mine = std::min(total * 55 / 100, std::max(total * percent / 100, minPx));
	const int othersBefore = total - sizes[index];
	for (int i = 0; i < sizes.size(); ++i)
	{
		if (i == index) { continue; }
		sizes[i] = othersBefore > 0 ? sizes[i] * (total - mine) / othersBefore : (total - mine) / (sizes.size() - 1);
	}
	sizes[index] = mine;
	splitter->setSizes(sizes);
}


ads::CDockWidget* DockLayout::focusedPanel() const
{
	// The panel that holds the keyboard focus, else the one ADS highlights
	for (QWidget* w = QApplication::focusWidget(); w; w = w->parentWidget())
	{
		if (auto dock = qobject_cast<ads::CDockWidget*>(w))
		{
			if (m_panels.key(dock).isEmpty()) { return nullptr; } // central area
			return dock;
		}
	}
	auto dock = m_manager->focusedDockWidget();
	return (dock && !m_panels.key(dock).isEmpty()) ? dock : nullptr;
}


void DockLayout::moveFocusedPanel(int arrowKey)
{
	auto dock = focusedPanel();
	if (!dock || !m_central) { return; }

	ads::DockWidgetArea area = ads::RightDockWidgetArea;
	switch (arrowKey)
	{
		case Qt::Key_Left: area = ads::LeftDockWidgetArea; break;
		case Qt::Key_Up: area = ads::TopDockWidgetArea; break;
		case Qt::Key_Down: area = ads::BottomDockWidgetArea; break;
		default: break;
	}

	// Place it next to the playlist, on that side
	auto newArea = m_manager->addDockWidget(area, dock, m_central->dockAreaWidget());
	dock->toggleView(true);
	QTimer::singleShot(0, this, [this, newArea]() { setSizes(newArea, 35); });
	if (dock->widget()) { dock->widget()->setFocus(); }
}


void DockLayout::saveState() const
{
	const QByteArray state = m_manager->saveState().toBase64();
	ConfigManager::inst()->setValue("ui", "dockstate", QString::fromLatin1(state));
}


bool DockLayout::restoreState()
{
	const QString saved = ConfigManager::inst()->value("ui", "dockstate");
	if (saved.isEmpty()) { return false; }
	m_currentPreset = ConfigManager::inst()->value("ui", "dockpreset", "hjkl");
	return m_manager->restoreState(QByteArray::fromBase64(saved.toLatin1()));
}

} // namespace lmms::gui
