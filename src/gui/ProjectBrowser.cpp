/*
 * ProjectBrowser.cpp - browser category: what is in the current project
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


#include "ProjectBrowser.h"

#include <QHeaderView>
#include <QTreeWidget>

#include "embed.h"
#include "Engine.h"
#include "GuiApplication.h"
#include "InstrumentTrack.h"
#include "InstrumentTrackView.h"
#include "MainWindow.h"
#include "Mixer.h"
#include "MixerView.h"
#include "PatternEditor.h"
#include "PatternStore.h"
#include "PatternTrack.h"
#include "Song.h"
#include "SongEditor.h"
#include "TrackView.h"

namespace lmms::gui
{

namespace
{
enum class Kind { Instrument = 1, Pattern, MixerChannel };
constexpr int KindRole = Qt::UserRole;
constexpr int IndexRole = Qt::UserRole + 1;
constexpr int TrackRole = Qt::UserRole + 2;

//! The view of `track` in the song editor or the pattern editor
InstrumentTrackView* viewOf(const Track* track)
{
	for (TrackContainerView* tcv : {static_cast<TrackContainerView*>(getGUI()->songEditor()->m_editor),
		static_cast<TrackContainerView*>(getGUI()->patternEditor()->m_editor)})
	{
		for (TrackView* v : tcv->trackViews())
		{
			if (v->getTrack() == track) { return dynamic_cast<InstrumentTrackView*>(v); }
		}
	}
	return nullptr;
}
} // namespace


ProjectBrowser::ProjectBrowser(QWidget* parent) :
	SideBarWidget(tr("Current project"), embed::getIconPixmap("project_file").transformed(QTransform().rotate(90)), parent)
{
	m_tree = new QTreeWidget(contentParent());
	m_tree->setObjectName("projectBrowserTree");
	m_tree->header()->hide();
	m_tree->setIndentation(14);
	m_tree->setToolTip(tr("Double-click: open the instrument, show the pattern or the mixer channel"));
	addContentWidget(m_tree);

	m_refresh.setSingleShot(true);
	m_refresh.setInterval(300);
	connect(&m_refresh, &QTimer::timeout, this, &ProjectBrowser::refresh);
	connect(m_tree, &QTreeWidget::itemActivated, this, &ProjectBrowser::activate);

	// Anything that changes the lists: refresh a moment later (once)
	Song* song = Engine::getSong();
	connect(song, &Song::projectLoaded, this, &ProjectBrowser::scheduleRefresh);
	for (TrackContainer* tc : {static_cast<TrackContainer*>(song), static_cast<TrackContainer*>(Engine::patternStore())})
	{
		connect(tc, &TrackContainer::trackAdded, this, [this](Track* t) {
			connect(t, &Track::nameChanged, this, &ProjectBrowser::scheduleRefresh);
			connect(t, &Track::colorChanged, this, &ProjectBrowser::scheduleRefresh);
			connect(t, &QObject::destroyed, this, &ProjectBrowser::scheduleRefresh);
			scheduleRefresh();
		});
	}
}


void ProjectBrowser::showEvent(QShowEvent* event)
{
	SideBarWidget::showEvent(event);
	refresh();
}


void ProjectBrowser::scheduleRefresh()
{
	if (isVisible()) { m_refresh.start(); }
}


void ProjectBrowser::refresh()
{
	m_tree->clear();
	auto addRoot = [this](const QString& name, const char* icon) {
		auto root = new QTreeWidgetItem(m_tree, {name});
		root->setIcon(0, QIcon(embed::getIconPixmap(icon, 16, 16)));
		root->setExpanded(true);
		return root;
	};
	auto colorIcon = [](const Track* t, const char* fallback) {
		if (!t->color()) { return QIcon(embed::getIconPixmap(fallback, 16, 16)); }
		QPixmap pm(12, 12);
		pm.fill(*t->color());
		return QIcon(pm);
	};

	// Instruments (playlist + pattern editor)
	QTreeWidgetItem* instruments = addRoot(tr("Instruments"), "tree_instruments");
	for (TrackContainer* tc : {static_cast<TrackContainer*>(Engine::getSong()), static_cast<TrackContainer*>(Engine::patternStore())})
	{
		for (Track* t : tc->tracks())
		{
			auto it = dynamic_cast<InstrumentTrack*>(t);
			if (!it) { continue; }
			auto item = new QTreeWidgetItem(instruments, {it->name()});
			item->setIcon(0, colorIcon(it, "instrument_track"));
			item->setData(0, KindRole, static_cast<int>(Kind::Instrument));
			item->setData(0, TrackRole, QVariant::fromValue(static_cast<void*>(it)));
			const QString group = it->channelGroup();
			if (!group.isEmpty()) { item->setToolTip(0, tr("Group: %1").arg(group)); }
		}
	}

	// Patterns
	QTreeWidgetItem* patterns = addRoot(tr("Patterns"), "pattern_track_btn");
	for (Track* t : Engine::getSong()->tracks())
	{
		auto pt = dynamic_cast<PatternTrack*>(t);
		if (!pt) { continue; }
		auto item = new QTreeWidgetItem(patterns, {pt->name()});
		item->setIcon(0, colorIcon(pt, "pattern_track"));
		item->setData(0, KindRole, static_cast<int>(Kind::Pattern));
		item->setData(0, IndexRole, pt->patternIndex());
	}

	// Mixer channels in use (not the master)
	QTreeWidgetItem* mixer = addRoot(tr("Mixer channels"), "mixer");
	for (int i = 1; i < Engine::mixer()->numChannels(); ++i)
	{
		MixerChannel* ch = Engine::mixer()->mixerChannel(i);
		auto item = new QTreeWidgetItem(mixer, {QString("%1  %2").arg(i).arg(ch->m_name)});
		if (ch->color())
		{
			QPixmap pm(12, 12);
			pm.fill(*ch->color());
			item->setIcon(0, QIcon(pm));
		}
		item->setData(0, KindRole, static_cast<int>(Kind::MixerChannel));
		item->setData(0, IndexRole, i);
	}
}


void ProjectBrowser::activate(QTreeWidgetItem* item)
{
	switch (static_cast<Kind>(item->data(0, KindRole).toInt()))
	{
		case Kind::Instrument:
		{
			// Check the track is still there before using it
			auto wanted = static_cast<Track*>(item->data(0, TrackRole).value<void*>());
			for (TrackContainer* tc : {static_cast<TrackContainer*>(Engine::getSong()), static_cast<TrackContainer*>(Engine::patternStore())})
			{
				for (Track* t : tc->tracks())
				{
					if (t != wanted) { continue; }
					if (auto view = viewOf(t)) { QMetaObject::invokeMethod(view, "toggleInstrumentWindow", Q_ARG(bool, true)); }
					return;
				}
			}
			scheduleRefresh();
			break;
		}
		case Kind::Pattern:
			Engine::patternStore()->setCurrentPattern(item->data(0, IndexRole).toInt());
			MainWindow::showEditorWindow(getGUI()->patternEditor());
			break;
		case Kind::MixerChannel:
			getGUI()->mixerView()->setCurrentMixerChannel(item->data(0, IndexRole).toInt());
			MainWindow::showEditorWindow(getGUI()->mixerView());
			break;
		default:
			item->setExpanded(!item->isExpanded());
			break;
	}
}

} // namespace lmms::gui
