/*
 * StepEditTest.cpp - FL step gestures and channel step commands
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
#include "PatternStore.h"
#include "StepEdit.h"
#include "StepPainter.h"

class StepEditTest : public QObject
{
	Q_OBJECT
	// Two channels of the pattern editor for every test (created once, like the other track tests)
	lmms::InstrumentTrack* m_a = nullptr;
	lmms::InstrumentTrack* m_b = nullptr;

	static QString stepsOf(lmms::MidiClip* clip)
	{
		QString out;
		for (int s = 0; s < clip->steps(); ++s) { out += clip->noteAtStep(s) ? 'x' : '.'; }
		return out;
	}

	static void setSteps(lmms::MidiClip* clip, const QString& steps)
	{
		clip->clearNotes();
		for (int s = 0; s < steps.size(); ++s) { if (steps[s] == 'x') { clip->addStepNote(s); } }
	}

private slots:
	void initTestCase()
	{
		lmms::Engine::init(true);
		m_a = new lmms::InstrumentTrack(lmms::Engine::patternStore());
		m_b = new lmms::InstrumentTrack(lmms::Engine::patternStore());
		lmms::gui::StepPainter::setBothButtons(true);
	}

	void cleanupTestCase()
	{
		lmms::Engine::destroy();
	}

	//! Left = on, right = off, dragging does every step in between
	void testPainter()
	{
		using namespace lmms::gui;
		auto clip = StepEdit::currentClip(m_a);
		QVERIFY(clip);
		setSteps(clip, "................");

		StepPainter painter;
		QVERIFY(painter.press(clip, 2, Qt::LeftButton));
		painter.moveTo(5);
		painter.release();
		QCOMPARE(stepsOf(clip), QString("..xxxx.........."));

		// A left click on a lit step keeps it lit (FL), a right drag turns steps off
		QVERIFY(painter.press(clip, 3, Qt::LeftButton));
		painter.release();
		QCOMPARE(stepsOf(clip), QString("..xxxx.........."));
		QVERIFY(painter.press(clip, 5, Qt::RightButton));
		painter.moveTo(4);
		painter.release();
		QCOMPARE(stepsOf(clip), QString("..xx............"));

		// Setting off: LMMS behaviour, the painter leaves the click to LMMS
		StepPainter::setBothButtons(false);
		QVERIFY(!painter.press(clip, 0, Qt::LeftButton));
		StepPainter::setBothButtons(true);
	}

	//! Ctrl+C on one channel, Ctrl+V on another: same steps and values
	void testCopyPaste()
	{
		using namespace lmms::gui;
		auto a = StepEdit::currentClip(m_a);
		auto b = StepEdit::currentClip(m_b);
		setSteps(a, "x...x...x.x.....");
		a->noteAtStep(4)->setVolume(40);
		setSteps(b, "xxxxxxxxxxxxxxxx");

		StepEdit::copy({m_a});
		QVERIFY(StepEdit::hasCopy());
		StepEdit::paste({m_b});
		QCOMPARE(stepsOf(b), QString("x...x...x.x....."));
		QCOMPARE(static_cast<int>(b->noteAtStep(4)->getVolume()), 40);

		StepEdit::cut({m_b});
		QCOMPARE(stepsOf(b), QString("................"));
	}

	//! Shift+Ctrl+Right moves every step one to the right, the last one wraps
	void testRotate()
	{
		using namespace lmms::gui;
		auto a = StepEdit::currentClip(m_a);
		setSteps(a, "x..............x");
		StepEdit::rotate({m_a}, 1);
		QCOMPARE(stepsOf(a), QString("xx.............."));
		StepEdit::rotate({m_a}, -1);
		QCOMPARE(stepsOf(a), QString("x..............x"));
	}
};

QTEST_GUILESS_MAIN(StepEditTest)
#include "StepEditTest.moc"
