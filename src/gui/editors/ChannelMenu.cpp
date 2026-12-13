/*
 * ChannelMenu.cpp - FL channel button menu for the pattern editor tracks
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

#include "ChannelMenu.h"

#include <QCoreApplication>
#include <QMenu>

#include "Engine.h"
#include "GraphEditor.h"
#include "GuiApplication.h"
#include "MainWindow.h"
#include "MidiClip.h"
#include "PatternEditor.h"
#include "PatternStore.h"
#include "PianoRoll.h"
#include "ShortcutManager.h"
#include "Song.h"
#include "Track.h"
#include "TrackLabelButton.h"
#include "TrackView.h"
#include "embed.h"

namespace lmms::gui::ChannelMenu
{

namespace
{

QString tr(const char* text)
{
	return QCoreApplication::translate("ChannelMenu", text);
}

void openInPianoRoll(MidiClip* clip)
{
	auto pianoRoll = getGUI()->pianoRoll();
	pianoRoll->setCurrentMidiClip(clip);
	MainWindow::showEditorWindow(pianoRoll);
	pianoRoll->show();
	pianoRoll->setFocus();
}

//! FL "Fill each N steps": one step out of `every`, the others off
void fillEach(MidiClip* clip, int every)
{
	clip->addJournalCheckPoint();
	for (int step = 0; step < clip->steps(); ++step)
	{
		clip->setStep(step, step % every == 0);
	}
	clip->updatePatternTrack();
	Engine::getSong()->setModified();
}

} // namespace


void exec(TrackView* view, TrackLabelButton* label, const QPoint& globalPos)
{
	Track* track = view->getTrack();
	auto clip = dynamic_cast<MidiClip*>(track->getClip(Engine::patternStore()->currentPattern()));
	GraphEditor* graphEditor = getGUI()->patternEditor()->graphEditor();

	QMenu menu(label);
	menu.setObjectName("channelMenu");
	QAction* pianoRoll = menu.addAction(embed::getIconPixmap("piano"), tr("Piano roll"));
	// The text after the tab is the shortcut column of the menu
	QAction* graph = menu.addAction(embed::getIconPixmap("graph_editor"),
		tr("Graph editor") + '\t' + ShortcutManager::inst()->keysText("pattern.graphEditor"));
	menu.addSeparator();
	QAction* rename = menu.addAction(embed::getIconPixmap("edit_rename"), tr("Rename"));
	menu.addSeparator();
	const int fills[3] = {2, 4, 8};
	QAction* fillActions[3];
	for (int i = 0; i < 3; ++i)
	{
		fillActions[i] = menu.addAction(tr("Fill each %1 steps").arg(fills[i]));
		fillActions[i]->setEnabled(clip != nullptr);
	}
	pianoRoll->setEnabled(clip != nullptr);

	QAction* chosen = menu.exec(globalPos);
	if (!chosen) { return; }
	if (chosen == pianoRoll) { openInPianoRoll(clip); }
	else if (chosen == graph) { graphEditor->toggleFor(track); }
	else if (chosen == rename) { label->rename(); }
	for (int i = 0; i < 3; ++i)
	{
		if (chosen == fillActions[i]) { fillEach(clip, fills[i]); }
	}
}

} // namespace lmms::gui::ChannelMenu
