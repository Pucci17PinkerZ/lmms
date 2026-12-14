/*
 * StepFill.cpp - step patterns of the FL advanced fill tool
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

#include "StepFill.h"

#include <QRandomGenerator>
#include <algorithm>
#include <numeric>

#include "Engine.h"
#include "MidiClip.h"
#include "Song.h"

namespace lmms::gui::StepFill
{

QVector<bool> fillEvery(int every, int length)
{
	QVector<bool> out(std::max(0, length), false);
	if (every <= 0) { return out; }
	for (int i = 0; i < out.size(); i += every) { out[i] = true; }
	return out;
}


QVector<bool> euclidean(int pulses, int length)
{
	QVector<bool> out(std::max(0, length), false);
	pulses = std::clamp(pulses, 0, out.size());
	if (pulses == 0) { return out; }
	// Even spread (Bresenham form of the Euclidean rhythm): 3 in 8 = x..x..x.
	for (int i = 0; i < out.size(); ++i) { out[i] = (i * pulses) % out.size() < pulses; }
	return out;
}


QVector<bool> random(int pulses, int length)
{
	QVector<bool> out(std::max(0, length), false);
	pulses = std::clamp(pulses, 0, out.size());
	QVector<int> places(out.size());
	std::iota(places.begin(), places.end(), 0);
	std::shuffle(places.begin(), places.end(), *QRandomGenerator::global());
	for (int i = 0; i < pulses; ++i) { out[places[i]] = true; }
	return out;
}


QVector<bool> rotated(const QVector<bool>& steps, int by)
{
	const int n = steps.size();
	if (n == 0) { return steps; }
	QVector<bool> out(n);
	for (int i = 0; i < n; ++i) { out[((i + by) % n + n) % n] = steps[i]; }
	return out;
}


QVector<bool> read(MidiClip* clip)
{
	QVector<bool> out;
	if (!clip) { return out; }
	for (int s = 0; s < clip->steps(); ++s) { out.append(clip->noteAtStep(s) != nullptr); }
	return out;
}


void write(MidiClip* clip, const QVector<bool>& sequence)
{
	if (!clip || sequence.isEmpty()) { return; }
	while (clip->steps() < sequence.size()) { clip->addSteps(); }
	for (int s = 0; s < clip->steps(); ++s) { clip->setStep(s, sequence[s % sequence.size()]); }
	clip->updatePatternTrack();
	Engine::getSong()->setModified();
}

} // namespace lmms::gui::StepFill
