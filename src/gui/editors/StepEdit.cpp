/*
 * StepEdit.cpp - FL channel commands on steps: copy, cut, paste, rotate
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

#include "StepEdit.h"

#include <algorithm>
#include <memory>
#include <vector>

#include "Engine.h"
#include "MidiClip.h"
#include "Note.h"
#include "PatternStore.h"
#include "Song.h"
#include "Track.h"

namespace lmms::gui::StepEdit
{

namespace
{

struct CopiedClip
{
	std::vector<std::unique_ptr<Note>> notes;
	int steps = 0;
};

std::vector<CopiedClip> s_copies;

void changed(MidiClip* clip)
{
	clip->updatePatternTrack();
	Engine::getSong()->setModified();
}

} // namespace


MidiClip* currentClip(Track* track)
{
	if (!track || track->type() != Track::Type::Instrument) { return nullptr; }
	return dynamic_cast<MidiClip*>(track->getClip(Engine::patternStore()->currentPattern()));
}


void copy(const QList<Track*>& tracks)
{
	std::vector<CopiedClip> copies;
	for (Track* track : tracks)
	{
		MidiClip* clip = currentClip(track);
		if (!clip) { continue; }
		CopiedClip copied;
		copied.steps = clip->steps();
		for (const Note* note : clip->notes()) { copied.notes.emplace_back(note->clone()); }
		copies.push_back(std::move(copied));
	}
	if (!copies.empty()) { s_copies = std::move(copies); }
}


void cut(const QList<Track*>& tracks)
{
	copy(tracks);
	for (Track* track : tracks)
	{
		MidiClip* clip = currentClip(track);
		if (!clip || clip->notes().empty()) { continue; }
		clip->addJournalCheckPoint();
		clip->clearNotes();
		changed(clip);
	}
}


bool hasCopy()
{
	return !s_copies.empty();
}


void paste(const QList<Track*>& tracks)
{
	if (s_copies.empty()) { return; }
	int i = 0;
	for (Track* track : tracks)
	{
		MidiClip* clip = currentClip(track);
		if (!clip) { continue; }
		const CopiedClip& copied = s_copies[i++ % s_copies.size()];
		clip->addJournalCheckPoint();
		clip->clearNotes();
		// Enough steps for the pasted ones (never fewer than the clip had)
		while (clip->steps() < copied.steps) { clip->addSteps(); }
		for (const auto& note : copied.notes) { clip->addNote(*note, false); }
		changed(clip);
	}
}


void rotateNotes(const QList<Track*>& tracks, int direction)
{
	for (Track* track : tracks)
	{
		MidiClip* clip = currentClip(track);
		if (!clip) { continue; }
		const tick_t stepLength = TimePos::stepPosition(1).getTicks();
		const tick_t loop = std::max<tick_t>(stepLength, clip->length().getTicks());
		bool moved = false;
		for (Note* note : clip->notes())
		{
			if (note->type() == Note::Type::Step) { continue; }
			if (!moved) { clip->addJournalCheckPoint(); moved = true; }
			note->setPos(TimePos((note->pos().getTicks() + direction * stepLength + loop) % loop));
		}
		if (!moved) { continue; }
		clip->rearrangeAllNotes();
		emit clip->dataChanged();
		changed(clip);
	}
}


void rotate(const QList<Track*>& tracks, int direction)
{
	for (Track* track : tracks)
	{
		MidiClip* clip = currentClip(track);
		if (!clip || clip->steps() < 2) { continue; }
		const tick_t stepLength = TimePos::stepPosition(1).getTicks();
		const tick_t loop = stepLength * clip->steps();
		bool moved = false;
		for (Note* note : clip->notes())
		{
			if (note->type() != Note::Type::Step) { continue; } // piano roll notes stay
			if (!moved) { clip->addJournalCheckPoint(); moved = true; }
			// Keep the note's shift inside its step (graph editor "Shift")
			const tick_t pos = (note->pos().getTicks() + direction * stepLength + loop) % loop;
			note->setPos(TimePos(pos));
		}
		if (!moved) { continue; }
		clip->rearrangeAllNotes();
		emit clip->dataChanged();
		changed(clip);
	}
}

} // namespace lmms::gui::StepEdit
