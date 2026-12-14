/*
 * StepPainter.cpp - FL step sequencer mouse gestures on a pattern editor clip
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

#include "StepPainter.h"

#include <algorithm>

#include "ConfigManager.h"
#include "Engine.h"
#include "Song.h"

namespace lmms::gui
{

bool StepPainter::bothButtons()
{
	// FL default: on
	return ConfigManager::inst()->value("ui", "stepbothbuttons", "1").toInt() != 0;
}


void StepPainter::setBothButtons(bool on)
{
	ConfigManager::inst()->setValue("ui", "stepbothbuttons", on ? "1" : "0");
}


bool StepPainter::press(MidiClip* clip, int step, Qt::MouseButton button)
{
	if (!clip || step < 0 || step >= clip->steps() || !bothButtons()) { return false; }
	if (button != Qt::LeftButton && button != Qt::RightButton) { return false; }
	m_clip = clip;
	m_turnOn = button == Qt::LeftButton;
	m_active = true;
	m_lastStep = step;
	clip->addJournalCheckPoint(); // one undo step for the whole drag
	set(step);
	return true;
}


void StepPainter::moveTo(int step)
{
	if (!m_active || !m_clip) { return; }
	step = std::clamp(step, 0, m_clip->steps() - 1);
	const int dir = step >= m_lastStep ? 1 : -1;
	for (int s = m_lastStep + dir; dir > 0 ? s <= step : s >= step; s += dir) { set(s); }
	m_lastStep = step;
}


void StepPainter::release()
{
	m_active = false;
	m_clip = nullptr;
}


void StepPainter::set(int step)
{
	const bool isOn = m_clip->noteAtStep(step) != nullptr;
	if (m_turnOn == isOn) { return; }
	if (m_turnOn) { m_clip->addStepNote(step); }
	else { m_clip->setStep(step, false); }
	m_clip->updatePatternTrack(); // playlist pattern clip, piano roll
	Engine::getSong()->setModified();
}

} // namespace lmms::gui
