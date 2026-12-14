/*
 * InstrumentTrackLifetimeTest.cpp - creating a track after another one was deleted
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
#include <cstring>
#include <memory>

#include "Engine.h"
#include "InstrumentTrack.h"
#include "Song.h"

class InstrumentTrackLifetimeTest : public QObject
{
	Q_OBJECT
private slots:
	void initTestCase()
	{
		lmms::Engine::init(true);
	}

	void cleanupTestCase()
	{
		lmms::Engine::destroy();
	}

	//! Each new instrument track takes the MIDI auto-assignment from the previous one.
	//! With no MIDI device, a deleted track used to stay registered: the next track
	//! called it (a crash when a new project replaces the tracks).
	void testNewTrackAfterDeletedOne()
	{
		using namespace lmms;
		for (int i = 0; i < 5; ++i)
		{
			auto first = new InstrumentTrack(Engine::getSong());
			delete first;
			// Take the freed place with garbage: a pointer left on the deleted track now
			// points at it (otherwise the new track would land right there and hide the bug)
			auto filler = std::make_unique<unsigned char[]>(sizeof(InstrumentTrack));
			std::memset(filler.get(), 0xA5, sizeof(InstrumentTrack));
			auto second = new InstrumentTrack(Engine::getSong());
			delete second;
		}
		QVERIFY(true); // reaching this line is the test
	}
};

QTEST_GUILESS_MAIN(InstrumentTrackLifetimeTest)
#include "InstrumentTrackLifetimeTest.moc"
