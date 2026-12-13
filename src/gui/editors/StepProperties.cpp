/*
 * StepProperties.cpp - per-step values edited by the graph editor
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

#include "StepProperties.h"

#include <QCoreApplication>
#include <QVector>
#include <algorithm>
#include <cmath>
#include <tuple>

#include "AutomationClip.h"
#include "DetuningHelper.h"
#include "MidiClip.h"
#include "Note.h"
#include "TimePos.h"

namespace lmms::gui
{

namespace
{

// Same order as the StepProperty enum. Texts are translated in the "GraphEditor" context.
const StepPropertyInfo s_infos[StepPropertyCount] = {
	{QT_TRANSLATE_NOOP("GraphEditor", "Note"),
		QT_TRANSLATE_NOOP("GraphEditor", "Pitch of each step (for drums and effects; melodies go in the piano roll)"),
		0, NumKeys - 1, DefaultKey, 1, false, false},
	{QT_TRANSLATE_NOOP("GraphEditor", "Velocity"),
		QT_TRANSLATE_NOOP("GraphEditor", "Volume of each step"),
		MinVolume, MaxVolume, DefaultVolume, 1, false, true},
	{QT_TRANSLATE_NOOP("GraphEditor", "Pan"),
		QT_TRANSLATE_NOOP("GraphEditor", "Left/right position of each step"),
		PanningLeft, PanningRight, DefaultPanning, 1, true, true},
	{QT_TRANSLATE_NOOP("GraphEditor", "Fine pitch"),
		QT_TRANSLATE_NOOP("GraphEditor", "Fine tuning of each step, +/- 100 cents"),
		-100, 100, 0, 1, true, true},
	{QT_TRANSLATE_NOOP("GraphEditor", "Shift"),
		QT_TRANSLATE_NOOP("GraphEditor", "Delay of each step inside its 16th note (100 % = 99 % of a step)"),
		0, 100, 0, 0, false, true},
};

const char* const s_keyNames[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};

int ticksPerStep()
{
	return std::max(1, static_cast<int>(TimePos::stepPosition(1)));
}

//! FL: 100 % shift = 99 % of one step
float shiftPercentToTicks(float percent)
{
	const int maxTicks = ticksPerStep() - 1;
	const int ticks = static_cast<int>(std::lround(percent / 100.f * 0.99f * ticksPerStep()));
	return static_cast<float>(std::clamp(ticks, 0, maxTicks));
}

float shiftTicksToPercent(int ticks)
{
	return std::min(100.f, ticks * 100.f / (0.99f * ticksPerStep()));
}

float detuneCents(const Note& note)
{
	if (!note.hasDetuningInfo()) { return 0.f; }
	return note.detuning()->automationClip()->valueAt(TimePos(0)) * 100.f;
}

void setDetuneCents(Note* note, float cents)
{
	const float semitones = cents / 100.f;
	if (!note->detuning())
	{
		if (std::abs(semitones) < 1e-6f) { return; }
		note->createDetuning();
	}
	AutomationClip* curve = note->detuning()->automationClip();
	if (curve->getTimeMap().size() <= 1)
	{
		// A constant offset: one point at the start (none at 0 cents, the project stays clean)
		curve->clear();
		if (std::abs(semitones) >= 1e-6f) { curve->putValue(TimePos(0), semitones, false, true); }
		return;
	}
	// A pitch bend drawn in the piano roll: move the whole curve, keep its shape
	const float delta = semitones - curve->valueAt(TimePos(0));
	QVector<std::tuple<int, float, float>> nodes;
	for (auto it = curve->getTimeMap().cbegin(); it != curve->getTimeMap().cend(); ++it)
	{
		nodes.append({it.key(), it.value().getInValue(), it.value().getOutValue()});
	}
	for (const auto& [time, in, out] : nodes)
	{
		curve->putValues(TimePos(time), in + delta, out + delta, false, true);
	}
}

} // namespace


const StepPropertyInfo& stepPropertyInfo(StepProperty property)
{
	return s_infos[static_cast<int>(property)];
}


bool stepValue(MidiClip* clip, int step, StepProperty property, float& value)
{
	const Note* note = clip ? clip->noteAtStep(step) : nullptr;
	if (!note) { return false; }
	switch (property)
	{
		case StepProperty::Note: value = note->key(); break;
		case StepProperty::Velocity: value = note->getVolume(); break;
		case StepProperty::Pan: value = note->getPanning(); break;
		case StepProperty::FinePitch: value = detuneCents(*note); break;
		case StepProperty::Shift:
			value = shiftTicksToPercent(note->pos().getTicks() - TimePos::stepPosition(step).getTicks());
			break;
	}
	return true;
}


void setStepValue(MidiClip* clip, int step, StepProperty property, float value)
{
	Note* note = clip ? clip->noteAtStep(step) : nullptr;
	if (!note) { return; }
	const StepPropertyInfo& info = stepPropertyInfo(property);
	value = std::clamp(value, info.min, info.max);
	switch (property)
	{
		case StepProperty::Note: note->setKey(static_cast<int>(std::lround(value))); break;
		case StepProperty::Velocity: note->setVolume(static_cast<volume_t>(std::lround(value))); break;
		case StepProperty::Pan: note->setPanning(static_cast<panning_t>(std::lround(value))); break;
		case StepProperty::FinePitch: setDetuneCents(note, std::round(value)); break;
		case StepProperty::Shift:
			note->setPos(TimePos::stepPosition(step) + static_cast<int>(shiftPercentToTicks(value)));
			clip->rearrangeAllNotes(); // notes stay sorted by position
			break;
	}
}


QString stepValueText(StepProperty property, float value)
{
	const auto tr = [](const char* text) { return QCoreApplication::translate("GraphEditor", text); };
	const int v = static_cast<int>(std::lround(value));
	switch (property)
	{
		case StepProperty::Note:
		{
			// Same names as the piano roll: MIDI octaves, key 69 = A4 (440 Hz)
			const int key = std::clamp(v, 0, NumKeys - 1);
			return QString("%1%2").arg(s_keyNames[key % 12]).arg(FirstOctave + key / KeysPerOctave);
		}
		case StepProperty::Velocity: return QString("%1%").arg(v);
		case StepProperty::Pan:
			if (v == 0) { return tr("centered"); }
			return v < 0 ? tr("%1% left").arg(-v) : tr("%1% right").arg(v);
		case StepProperty::FinePitch: return tr("%1 cents").arg(v > 0 ? QString("+%1").arg(v) : QString::number(v));
		case StepProperty::Shift: return QString("%1%").arg(v);
	}
	return {};
}


float stepWheelIncrement(StepProperty property)
{
	if (property == StepProperty::Shift) { return shiftTicksToPercent(1); }
	return stepPropertyInfo(property).wheelStep;
}


float stepBaseValue(StepProperty property)
{
	const StepPropertyInfo& info = stepPropertyInfo(property);
	return info.bipolar ? (info.min + info.max) / 2 : info.min;
}

} // namespace lmms::gui
