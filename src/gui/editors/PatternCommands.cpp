/*
 * PatternCommands.cpp - the FL Patterns menu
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

#include "PatternCommands.h"

#include <QCoreApplication>
#include <QInputDialog>
#include <QMenu>
#include <QMessageBox>
#include <QRandomGenerator>
#include <algorithm>

#include "AutomationClip.h"
#include "ClipView.h"
#include "Engine.h"
#include "GuiApplication.h"
#include "MidiClip.h"
#include "PatternColors.h"
#include "PatternRenameDialog.h"
#include "PatternStore.h"
#include "PatternTrack.h"
#include "ShortcutManager.h"
#include "Song.h"
#include "SongEditor.h"
#include "TrackContentWidget.h"
#include "TrackView.h"

namespace lmms::gui::PatternCommands
{

namespace
{

QString tr(const char* text)
{
	return QCoreApplication::translate("PatternCommands", text);
}

PatternStore* store()
{
	return Engine::patternStore();
}

//! The clip of a pattern for a channel, without creating one
Clip* clipOf(Track* track, int pattern)
{
	const auto& clips = track->getClips();
	return pattern >= 0 && pattern < static_cast<int>(clips.size()) ? clips[pattern] : nullptr;
}

//! A new pattern at the end of the list, made current
int newPattern()
{
	Engine::getSong()->addPatternTrack();
	const int index = store()->numOfPatterns() - 1;
	store()->setCurrentPattern(index);
	return index;
}

//! The playlist row of the current pattern
TrackView* playlistRowOf(int pattern)
{
	Track* track = PatternTrack::findPatternTrack(pattern);
	SongEditorWindow* songEditor = getGUI()->songEditor();
	if (!track || !songEditor) { return nullptr; }
	for (TrackView* view : songEditor->m_editor->trackViews())
	{
		if (view->getTrack() == track) { return view; }
	}
	return nullptr;
}

} // namespace


bool isEmpty(int pattern)
{
	for (Track* track : store()->tracks())
	{
		Clip* clip = clipOf(track, pattern);
		if (auto midi = dynamic_cast<MidiClip*>(clip); midi && !midi->notes().empty()) { return false; }
		if (auto automation = dynamic_cast<AutomationClip*>(clip); automation && !automation->getTimeMap().isEmpty())
		{
			return false;
		}
	}
	return true;
}


void findEmpty(bool fromStart, bool askName, QWidget* parent)
{
	const int count = store()->numOfPatterns();
	int found = -1;
	for (int i = fromStart ? 0 : store()->currentPattern() + 1; i < count && found < 0; ++i)
	{
		if (isEmpty(i)) { found = i; }
	}
	if (found >= 0) { store()->setCurrentPattern(found); }
	else { newPattern(); }
	if (askName) { PatternRenameDialog::openForCurrentPattern(parent); }
}


void insertOne()
{
	const int target = std::max(0, store()->currentPattern());
	int index = newPattern();
	// Walk the new pattern down to where the current one was
	for (; index > target; --index)
	{
		PatternTrack::swapPatternTracks(PatternTrack::findPatternTrack(index), PatternTrack::findPatternTrack(index - 1));
	}
	store()->setCurrentPattern(target);
	Engine::getSong()->setModified();
}


void moveCurrent(bool up)
{
	const int current = store()->currentPattern();
	const int other = up ? current - 1 : current + 1;
	if (other < 0 || other >= store()->numOfPatterns()) { return; }
	// Swaps the two patterns; the current one follows the moved pattern
	PatternTrack::swapPatternTracks(PatternTrack::findPatternTrack(current), PatternTrack::findPatternTrack(other));
	Engine::getSong()->setModified();
}


void removeCurrent(QWidget* parent)
{
	TrackView* row = playlistRowOf(store()->currentPattern());
	if (!row) { return; }
	if (QMessageBox::question(parent, tr("Delete pattern"),
		tr("Delete the pattern \"%1\" and its clips in the playlist?").arg(row->getTrack()->name())) != QMessageBox::Yes)
	{
		return;
	}
	getGUI()->songEditor()->m_editor->deleteTrackView(row);
	Engine::getSong()->setModified();
}


void randomColor()
{
	if (Track* track = PatternTrack::findPatternTrack(store()->currentPattern()))
	{
		track->addJournalCheckPoint();
		track->setColor(patternColor(QRandomGenerator::global()->bounded(PatternColorCount)));
		Engine::getSong()->setModified();
	}
}


void transpose(QWidget* parent)
{
	bool ok = false;
	const int semitones = QInputDialog::getInt(parent, tr("Transpose pattern"), tr("Semitones (+ up, - down):"),
		0, -48, 48, 1, &ok);
	if (!ok || semitones == 0) { return; }
	for (Track* track : store()->tracks())
	{
		auto clip = dynamic_cast<MidiClip*>(clipOf(track, store()->currentPattern()));
		if (!clip || clip->notes().empty()) { continue; }
		clip->addJournalCheckPoint();
		for (Note* note : clip->notes()) { note->setKey(std::clamp(note->key() + semitones, 0, NumKeys - 1)); }
		emit clip->dataChanged();
		clip->updatePatternTrack();
	}
	Engine::getSong()->setModified();
}


void selectInPlaylist()
{
	TrackView* row = playlistRowOf(store()->currentPattern());
	SongEditorWindow* songEditor = getGUI()->songEditor();
	if (!row || !songEditor) { return; }
	for (TrackView* view : songEditor->m_editor->trackViews())
	{
		for (ClipView* clipView : view->getTrackContentWidget()->findChildren<ClipView*>())
		{
			clipView->setSelected(view == row);
		}
	}
}


void splitByChannel()
{
	const int source = store()->currentPattern();
	Track* sourceTrack = PatternTrack::findPatternTrack(source);
	const QString sourceName = sourceTrack ? sourceTrack->name() : QString();
	for (Track* track : store()->tracks())
	{
		auto from = dynamic_cast<MidiClip*>(clipOf(track, source));
		if (!from || from->notes().empty()) { continue; }
		const int index = newPattern();
		auto to = dynamic_cast<MidiClip*>(track->getClip(index));
		if (!to) { continue; }
		while (to->steps() < from->steps()) { to->addSteps(); }
		for (const Note* note : from->notes()) { to->addNote(*note, false); }
		if (Track* pattern = PatternTrack::findPatternTrack(index)) { pattern->setName(sourceName + " - " + track->name()); }
	}
	store()->setCurrentPattern(source);
	Engine::getSong()->setModified();
}


void fillMenu(QMenu* menu, QWidget* parent)
{
	menu->clear();
	auto sm = ShortcutManager::inst();
	const auto keys = [sm](const char* id) { return "\t" + sm->keysText(id); };
	menu->addAction(tr("Find first empty") + keys("pattern.firstEmpty"), [parent]() { findEmpty(true, true, parent); });
	menu->addAction(tr("Find next empty") + keys("pattern.new"), [parent]() { findEmpty(false, true, parent); });
	menu->addAction(tr("Find next empty (no naming)"), [parent]() { findEmpty(false, false, parent); });
	menu->addSeparator();
	menu->addAction(tr("Select in playlist"), []() { selectInPlaylist(); });
	menu->addAction(tr("Rename and color") + keys("pattern.rename"), [parent]() { PatternRenameDialog::openForCurrentPattern(parent); });
	menu->addAction(tr("Random color"), []() { randomColor(); });
	menu->addAction(tr("Transpose..."), [parent]() { transpose(parent); });
	menu->addSeparator();
	menu->addAction(tr("Insert one") + keys("pattern.insert"), []() { insertOne(); });
	menu->addAction(tr("Clone") + keys("pattern.clone"), [sm]() { sm->trigger("pattern.clone"); });
	menu->addAction(tr("Delete"), [parent]() { removeCurrent(parent); });
	menu->addAction(tr("Move up") + "\tShift+Ctrl+Up", []() { moveCurrent(true); });
	menu->addAction(tr("Move down") + "\tShift+Ctrl+Down", []() { moveCurrent(false); });
	menu->addSeparator();
	menu->addAction(tr("Split by channel"), []() { splitByChannel(); });
}

} // namespace lmms::gui::PatternCommands
