/*
 * PatternCommandsTest.cpp - the FL Patterns menu commands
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
#include "PatternCommands.h"
#include "PatternStore.h"
#include "PatternTrack.h"
#include "Song.h"

using namespace lmms;

class PatternCommandsTest : public QObject
{
	Q_OBJECT
	InstrumentTrack* m_channel = nullptr;

	static QString names()
	{
		QStringList out;
		for (int i = 0; i < Engine::patternStore()->numOfPatterns(); ++i)
		{
			out << PatternTrack::findPatternTrack(i)->name();
		}
		return out.join(',');
	}

	static void addPattern(const QString& name, bool withNotes, InstrumentTrack* channel)
	{
		Engine::getSong()->addPatternTrack();
		const int index = Engine::patternStore()->numOfPatterns() - 1;
		PatternTrack::findPatternTrack(index)->setName(name);
		if (withNotes) { dynamic_cast<MidiClip*>(channel->getClip(index))->addStepNote(0); }
	}

private slots:
	void initTestCase()
	{
		Engine::init(true);
		m_channel = new InstrumentTrack(Engine::patternStore());
		addPattern("A", true, m_channel);
		addPattern("B", false, m_channel);
		addPattern("C", true, m_channel);
		addPattern("D", false, m_channel);
	}

	void cleanupTestCase()
	{
		Engine::destroy();
	}

	void testEmptyPatterns()
	{
		QVERIFY(!gui::PatternCommands::isEmpty(0));
		QVERIFY(gui::PatternCommands::isEmpty(1));
		Engine::patternStore()->setCurrentPattern(2);
		gui::PatternCommands::findEmpty(false, false, nullptr); // next empty after C: D
		QCOMPARE(Engine::patternStore()->currentPattern(), 3);
		gui::PatternCommands::findEmpty(true, false, nullptr);  // first empty: B
		QCOMPARE(Engine::patternStore()->currentPattern(), 1);
	}

	void testMove()
	{
		QCOMPARE(names(), QString("A,B,C,D"));
		Engine::patternStore()->setCurrentPattern(2);
		gui::PatternCommands::moveCurrent(true); // C goes before B and stays current
		QCOMPARE(names(), QString("A,C,B,D"));
		QCOMPARE(Engine::patternStore()->currentPattern(), 1);
		QVERIFY(!gui::PatternCommands::isEmpty(1)); // C kept its notes
		gui::PatternCommands::moveCurrent(false);
		QCOMPARE(names(), QString("A,B,C,D"));
	}

	void testInsert()
	{
		Engine::patternStore()->setCurrentPattern(1);
		gui::PatternCommands::insertOne(); // a new empty pattern before B
		QCOMPARE(Engine::patternStore()->numOfPatterns(), 5);
		QCOMPARE(Engine::patternStore()->currentPattern(), 1);
		QVERIFY(gui::PatternCommands::isEmpty(1));
		QVERIFY(names().startsWith("A,"));
		QVERIFY(names().endsWith(",B,C,D"));
		QVERIFY(!gui::PatternCommands::isEmpty(3)); // C still has its notes
	}
};

QTEST_GUILESS_MAIN(PatternCommandsTest)
#include "PatternCommandsTest.moc"
