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

#include "ConfigManager.h"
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

	layout->addWidget(add);
	layout->addWidget(remove);
	layout->addStretch();
}


void PatternRackBar::fillAddMenu()
{
	m_addMenu->clear();

	// Native instruments (plugins with sub-plugins, like LADSPA, are in the browser)
	auto descs = getPluginFactory()->descriptors(Plugin::Type::Instrument);
	std::sort(descs.begin(), descs.end(), [](auto a, auto b) { return qstricmp(a->displayName, b->displayName) < 0; });
	for (const Plugin::Descriptor* desc : descs)
	{
		if (desc->subPluginFeatures) { continue; }
		const QString name = desc->name;
		QAction* a = m_addMenu->addAction(desc->logo ? desc->logo->pixmap() : QPixmap(),
			desc->displayName, this, [this, name]() { addInstrument(m_ps, name); });
		a->setToolTip(tr(desc->description));
	}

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
