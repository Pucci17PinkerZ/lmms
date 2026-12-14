/*
 * StepFillTest.cpp - sequences of the FL advanced fill tool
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

#include <QtTest>

#include "Engine.h"
#include "InstrumentTrack.h"
#include "MidiClip.h"
#include "Song.h"
#include "StepFill.h"

using namespace lmms::gui;

class StepFillTest : public QObject
{
	Q_OBJECT
	lmms::InstrumentTrack* m_track = nullptr;

	static QString text(const QVector<bool>& steps)
	{
		QString out;
		for (bool on : steps) { out += on ? 'x' : '.'; }
		return out;
	}

private slots:
	void initTestCase()
	{
		lmms::Engine::init(true);
		m_track = new lmms::InstrumentTrack(lmms::Engine::getSong());
	}

	void cleanupTestCase()
	{
		lmms::Engine::destroy();
	}

	void testEuclidean()
	{
		QCOMPARE(text(StepFill::euclidean(3, 8)), QString("x..x..x."));   // tresillo
		QCOMPARE(text(StepFill::euclidean(4, 16)), QString("x...x...x...x..."));
		QCOMPARE(text(StepFill::euclidean(0, 4)), QString("...."));
		QCOMPARE(text(StepFill::euclidean(9, 4)), QString("xxxx"));       // no more steps than the length
	}

	void testFillEvery()
	{
		QCOMPARE(text(StepFill::fillEvery(4, 16)), QString("x...x...x...x..."));
		QCOMPARE(text(StepFill::fillEvery(3, 8)), QString("x..x..x."));
	}

	void testRotateAndRandom()
	{
		QCOMPARE(text(StepFill::rotated(StepFill::euclidean(3, 8), 1)), QString(".x..x..x"));
		QCOMPARE(text(StepFill::rotated(StepFill::euclidean(3, 8), -1)), QString("..x..x.x"));
		const QVector<bool> r = StepFill::random(5, 16);
		QCOMPARE(static_cast<int>(std::count(r.begin(), r.end(), true)), 5);
	}

	//! A sequence shorter than the clip loops over it (FL)
	void testWriteLoops()
	{
		lmms::MidiClip clip(m_track);
		StepFill::write(&clip, StepFill::euclidean(3, 8));
		QCOMPARE(text(StepFill::read(&clip)), QString("x..x..x.x..x..x."));
	}
};

QTEST_GUILESS_MAIN(StepFillTest)
#include "StepFillTest.moc"
