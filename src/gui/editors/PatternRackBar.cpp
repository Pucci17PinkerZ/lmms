/*
 * PatternRackBar.cpp - + / - buttons under the pattern editor tracks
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


#include "PatternRackBar.h"

#include <algorithm>

#include <QCheckBox>
#include <QHBoxLayout>
#include <QMenu>
#include <QMessageBox>
#include <QToolButton>

#include <QComboBox>
#include <QInputDialog>
#include <QLabel>
#include <QRandomGenerator>

#include "ChannelGroups.h"
#include "ConfigManager.h"
#include "DeprecationHelper.h"
#include "PatternColors.h"
#include "TrackSelection.h"
#include "embed.h"
#include "Engine.h"
#include "GuiApplication.h"
#include "PatternEditor.h"
#include "TrackView.h"
#include "InstrumentTrack.h"
#include "PatternStore.h"
#include "Plugin.h"
#include "PluginFactory.h"
#include "Song.h"
#include "Track.h"

namespace lmms::gui
{

PatternRackBar::PatternRackBar(PatternStore* ps, QWidget* parent) :
	QWidget(parent),
	m_ps(ps)
{
	setObjectName("patternRackBar");
	auto layout = new QHBoxLayout(this);
	layout->setContentsMargins(6, 4, 6, 4);
	layout->setSpacing(4);

	auto add = new QToolButton(this);
	add->setObjectName("patternRackAdd");
	add->setText("+");
	add->setToolButtonStyle(Qt::ToolButtonTextOnly);
	add->setToolTip(tr("Add an instrument (like the FL channel rack)"));
	add->setPopupMode(QToolButton::InstantPopup);
	m_addMenu = new QMenu(add);
	add->setMenu(m_addMenu);
	connect(m_addMenu, &QMenu::aboutToShow, this, &PatternRackBar::fillAddMenu);

	auto remove = new QToolButton(this);
	remove->setObjectName("patternRackRemove");
	remove->setText(QString::fromUtf8("−")); // minus sign
	remove->setToolButtonStyle(Qt::ToolButtonTextOnly);
	remove->setToolTip(tr("Remove a track from the pattern editor"));
	remove->setPopupMode(QToolButton::InstantPopup);
	m_removeMenu = new QMenu(remove);
	remove->setMenu(m_removeMenu);
	connect(m_removeMenu, &QMenu::aboutToShow, this, &PatternRackBar::fillRemoveMenu);

	auto selection = new QToolButton(this);
	selection->setObjectName("patternRackRemove");
	selection->setText(tr("Selection"));
	selection->setToolButtonStyle(Qt::ToolButtonTextOnly);
	selection->setToolTip(tr("Actions on the selected tracks (Ctrl+click a track name to select it)"));
	selection->setPopupMode(QToolButton::InstantPopup);
	m_selectionMenu = new QMenu(selection);
	selection->setMenu(m_selectionMenu);
	connect(m_selectionMenu, &QMenu::aboutToShow, this, &PatternRackBar::fillSelectionMenu);

	// Channel groups filter (FL display filter): All / Drums / ...
	m_groups = new QComboBox(this);
	m_groups->setObjectName("channelGroupFilter");
	m_groups->setToolTip(tr("Show one group of tracks (PgUp / PgDn)"));
	m_groups->setMinimumWidth(120);
	connect(m_groups, QOverload<int>::of(&QComboBox::activated), this, [this](int i) {
		ChannelGroups::inst()->setCurrent(m_groups->itemData(i).toString());
	});
	connect(ChannelGroups::inst(), &ChannelGroups::changed, this, &PatternRackBar::refreshGroups);
	connect(ps, &TrackContainer::trackAdded, this, [this](Track* t) {
		connect(t, &Track::channelGroupChanged, this, [this]() { refreshGroups(); ChannelGroups::inst()->apply(); });
		refreshGroups();
	});

	// Alt+Up / Alt+Down move the selected tracks (works anywhere in the pattern editor)
	if (QWidget* host = parentWidget())
	{
		auto up = new QAction(host);
		up->setShortcut(keySequence(Qt::ALT, Qt::Key_Up));
		up->setShortcutContext(Qt::WidgetWithChildrenShortcut);
		connect(up, &QAction::triggered, this, [this]() { moveSelected(true); });
		host->addAction(up);
		auto down = new QAction(host);
		down->setShortcut(keySequence(Qt::ALT, Qt::Key_Down));
		down->setShortcutContext(Qt::WidgetWithChildrenShortcut);
		connect(down, &QAction::triggered, this, [this]() { moveSelected(false); });
		host->addAction(down);
	}

	layout->addWidget(add);
	layout->addWidget(remove);
	layout->addWidget(selection);
	layout->addStretch();
	layout->addWidget(new QLabel(tr("Group"), this));
	layout->addWidget(m_groups);
	refreshGroups();
}


void PatternRackBar::refreshGroups()
{
	const QSignalBlocker block(m_groups);
	m_groups->clear();
	m_groups->addItem(tr("All tracks"), QString());
	for (const QString& g : ChannelGroups::inst()->groups()) { m_groups->addItem(g, g); }
	const int i = m_groups->findData(ChannelGroups::inst()->current());
	m_groups->setCurrentIndex(std::max(0, i));
}


void PatternRackBar::fillSelectionMenu()
{
	m_selectionMenu->clear();
	auto editor = getGUI()->patternEditor()->m_editor;
	const int count = TrackSelection::inst()->tracks(editor).size();
	auto sel = TrackSelection::inst();
	m_selectionMenu->addAction(tr("Select all"), this, [sel, editor]() { sel->selectAll(editor); });
	m_selectionMenu->addAction(tr("Select none"), this, [sel]() { sel->clear(); });
	m_selectionMenu->addSeparator();
	auto add = [this, count](const QString& text, auto fn) {
		QAction* a = m_selectionMenu->addAction(text, this, fn);
		a->setEnabled(count > 0);
		return a;
	};
	add(tr("Clone selected (%1)").arg(count), [this]() { cloneSelected(); });
	add(tr("Delete selected (%1)").arg(count), [this]() { deleteSelected(); });
	add(tr("Move selected up (Alt+Up)"), [this]() { moveSelected(true); });
	add(tr("Move selected down (Alt+Down)"), [this]() { moveSelected(false); });
	m_selectionMenu->addSeparator();
	add(tr("Color selected: gradient"), [this]() { colorSelected(true); });
	add(tr("Color selected: random"), [this]() { colorSelected(false); });
	m_selectionMenu->addSeparator();
	add(tr("Group selected..."), [this]() { groupSelected(); });
	add(tr("Remove selected from their group"), [this, editor]() {
		for (Track* t : TrackSelection::inst()->tracks(editor)) { t->setChannelGroup({}); }
		Engine::getSong()->setModified();
	});
}


void PatternRackBar::cloneSelected()
{
	auto editor = getGUI()->patternEditor()->m_editor;
	for (Track* t : TrackSelection::inst()->tracks(editor)) { t->clone(); }
	Engine::getSong()->setModified();
}


void PatternRackBar::deleteSelected()
{
	auto editor = getGUI()->patternEditor()->m_editor;
	const QList<Track*> tracks = TrackSelection::inst()->tracks(editor);
	if (tracks.isEmpty()) { return; }
	if (QMessageBox::question(this, tr("Delete tracks"),
		tr("Delete the %1 selected tracks and their notes?").arg(tracks.size())) != QMessageBox::Yes)
	{
		return;
	}
	for (Track* t : tracks)
	{
		for (TrackView* view : editor->trackViews())
		{
			if (view->getTrack() == t) { editor->deleteTrackView(view); break; }
		}
	}
	TrackSelection::inst()->clear();
	Engine::getSong()->setModified();
}


void PatternRackBar::moveSelected(bool up)
{
	auto editor = getGUI()->patternEditor()->m_editor;
	QList<Track*> tracks = TrackSelection::inst()->tracks(editor);
	if (!up) { std::reverse(tracks.begin(), tracks.end()); }
	// A selected track stays in place at the edge, and so does every selected track
	// stacked right behind it: the selection keeps its order (FL "Move selected up/down")
	QList<const TrackView*> blocked;
	for (Track* t : tracks)
	{
		for (TrackView* view : editor->trackViews())
		{
			if (view->getTrack() != t) { continue; }
			const TrackView* neighbour = editor->shownNeighbour(view, up);
			if (!neighbour || blocked.contains(neighbour)) { blocked.append(view); break; }
			if (up) { editor->moveTrackViewUp(view); }
			else { editor->moveTrackViewDown(view); }
			break;
		}
	}
	Engine::getSong()->setModified();
}


void PatternRackBar::colorSelected(bool gradient)
{
	auto editor = getGUI()->patternEditor()->m_editor;
	const QList<Track*> tracks = TrackSelection::inst()->tracks(editor);
	const int n = tracks.size();
	for (int i = 0; i < n; ++i)
	{
		QColor c;
		if (gradient)
		{
			// From red to violet across the selection (same lightness as the palette)
			const QColor a = patternColor(0), b = patternColor(8);
			const double k = n > 1 ? static_cast<double>(i) / (n - 1) : 0.0;
			c = QColor::fromHsvF(a.hsvHueF() + (b.hsvHueF() - a.hsvHueF()) * k,
				a.hsvSaturationF(), a.valueF());
		}
		else
		{
			c = patternColor(QRandomGenerator::global()->bounded(PatternColorCount));
		}
		tracks[i]->addJournalCheckPoint();
		tracks[i]->setColor(c);
	}
	Engine::getSong()->setModified();
}


void PatternRackBar::groupSelected()
{
	auto editor = getGUI()->patternEditor()->m_editor;
	const QList<Track*> tracks = TrackSelection::inst()->tracks(editor);
	if (tracks.isEmpty()) { return; }
	bool ok = false;
	const QString name = QInputDialog::getItem(this, tr("Group selected tracks"),
		tr("Group name (new or existing):"), ChannelGroups::inst()->groups(), 0, true, &ok).trimmed();
	if (!ok || name.isEmpty()) { return; }
	for (Track* t : tracks) { t->setChannelGroup(name); }
	Engine::getSong()->setModified();
	refreshGroups();
}


void PatternRackBar::fillInstrumentMenu(QMenu* menu, PatternStore* ps)
{
	// Native instruments (plugins with sub-plugins, like LADSPA, are in the browser)
	auto descs = getPluginFactory()->descriptors(Plugin::Type::Instrument);
	std::sort(descs.begin(), descs.end(), [](auto a, auto b) { return qstricmp(a->displayName, b->displayName) < 0; });
	for (const Plugin::Descriptor* desc : descs)
	{
		if (desc->subPluginFeatures) { continue; }
		const QString name = desc->name;
		QAction* a = menu->addAction(desc->logo ? desc->logo->pixmap() : QPixmap(),
			desc->displayName, menu, [ps, name]() { addInstrument(ps, name); });
		a->setToolTip(tr(desc->description));
	}
}


void PatternRackBar::fillAddMenu()
{
	m_addMenu->clear();
	fillInstrumentMenu(m_addMenu, m_ps);

	m_addMenu->addSeparator();
	m_addMenu->addAction(embed::getIconPixmap("add_sample_track"), tr("Sample track"), this,
		[this]() { (void) Track::create(Track::Type::Sample, m_ps); });
	m_addMenu->addAction(embed::getIconPixmap("add_automation"), tr("Automation track"), this,
		[this]() { (void) Track::create(Track::Type::Automation, m_ps); });
}


void PatternRackBar::fillRemoveMenu()
{
	m_removeMenu->clear();
	const auto& tracks = m_ps->tracks();
	if (tracks.empty())
	{
		m_removeMenu->addAction(tr("No track"))->setEnabled(false);
		return;
	}
	for (Track* track : tracks)
	{
		m_removeMenu->addAction(embed::getIconPixmap("cancel", 16, 16), tr("Remove \"%1\"").arg(track->name()),
			this, [this, track]() { removeTrack(track, this); });
	}
}


void PatternRackBar::addInstrument(PatternStore* ps, const QString& plugin)
{
	auto track = dynamic_cast<InstrumentTrack*>(Track::create(Track::Type::Instrument, ps));
	if (!track) { return; }
	// FL: a new channel goes into the group on screen
	track->setChannelGroup(ChannelGroups::inst()->current());
	track->loadInstrument(plugin);
	Engine::getSong()->setModified();
}


void PatternRackBar::removeTrack(Track* track, QWidget* parent)
{
	// Same warning as "Remove this track" in the track menu
	if (ConfigManager::inst()->value("ui", "trackdeletionwarning", "1").toInt())
	{
		QMessageBox box(QMessageBox::Question, tr("Confirm removal"),
			tr("Remove \"%1\" and its notes?").arg(track->name()),
			QMessageBox::Ok | QMessageBox::Cancel, parent);
		auto dontAsk = new QCheckBox(tr("Don't ask again"), &box);
		box.setCheckBox(dontAsk);
		connect(dontAsk, &QCheckBox::toggled, [](bool on) {
			ConfigManager::inst()->setValue("ui", "trackdeletionwarning", on ? "0" : "1");
		});
		if (box.exec() != QMessageBox::Ok) { return; }
	}
	// Same path as the track menu: remove the view, then the track
	if (auto editor = getGUI()->patternEditor())
	{
		for (TrackView* view : editor->m_editor->trackViews())
		{
			if (view->getTrack() == track)
			{
				editor->m_editor->deleteTrackView(view);
				Engine::getSong()->setModified();
				return;
			}
		}
	}
}

} // namespace lmms::gui
