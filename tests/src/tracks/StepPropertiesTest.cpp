/*
 * StepPropertiesTest.cpp - graph editor values of pattern steps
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

#include <QDomDocument>
#include <QtTest>

#include "AutomationClip.h"
#include "DetuningHelper.h"
#include "Engine.h"
#include "InstrumentTrack.h"
#include "MidiClip.h"
#include "Song.h"
#include "StepProperties.h"

using lmms::gui::StepProperty;

class StepPropertiesTest : public QObject
{
	Q_OBJECT
	//! One instrument track for every test (like the other track tests): only the clips change
	lmms::InstrumentTrack* m_track = nullptr;

private slots:
	void initTestCase()
	{
		lmms::Engine::init(true);
		m_track = new lmms::InstrumentTrack(lmms::Engine::getSong());
	}

	void cleanupTestCase()
	{
		delete m_track;
		lmms::Engine::destroy();
	}

	//! An off step has no value, an on step starts at the defaults
	void testDefaults()
	{
		using namespace lmms;
		MidiClip clip(m_track);
		clip.addStepNote(2);

		float v = -1;
		QVERIFY(!gui::stepValue(&clip, 0, StepProperty::Velocity, v));
		QVERIFY(gui::stepValue(&clip, 2, StepProperty::Velocity, v));
		QCOMPARE(v, 100.f);
		QVERIFY(gui::stepValue(&clip, 2, StepProperty::Note, v));
		QCOMPARE(v, static_cast<float>(DefaultKey));
		QVERIFY(gui::stepValue(&clip, 2, StepProperty::Pan, v));
		QCOMPARE(v, 0.f);
		QVERIFY(gui::stepValue(&clip, 2, StepProperty::FinePitch, v));
		QCOMPARE(v, 0.f);
		QVERIFY(gui::stepValue(&clip, 2, StepProperty::Shift, v));
		QCOMPARE(v, 0.f);
	}

	//! Values are stored on the note, clamped to their range
	void testSetValues()
	{
		using namespace lmms;
		MidiClip clip(m_track);
		Note* note = clip.addStepNote(1);

		gui::setStepValue(&clip, 1, StepProperty::Velocity, 150.4f);
		QCOMPARE(static_cast<int>(note->getVolume()), 150);
		gui::setStepValue(&clip, 1, StepProperty::Velocity, 999.f);
		QCOMPARE(static_cast<int>(note->getVolume()), 200);
		gui::setStepValue(&clip, 1, StepProperty::Pan, -40.f);
		QCOMPARE(static_cast<int>(note->getPanning()), -40);
		gui::setStepValue(&clip, 1, StepProperty::Note, 60.f);
		QCOMPARE(note->key(), 60);
		// Nothing happens on an off step
		gui::setStepValue(&clip, 3, StepProperty::Velocity, 10.f);
		QCOMPARE(clip.notes().size(), static_cast<size_t>(1));
	}

	//! Fine pitch is a constant detuning in semitones; 0 cents leaves no curve
	void testFinePitch()
	{
		using namespace lmms;
		MidiClip clip(m_track);
		Note* note = clip.addStepNote(0);

		gui::setStepValue(&clip, 0, StepProperty::FinePitch, 25.f);
		QVERIFY(note->hasDetuningInfo());
		QCOMPARE(note->detuning()->automationClip()->valueAt(TimePos(0)), 0.25f);
		float v = 0;
		QVERIFY(gui::stepValue(&clip, 0, StepProperty::FinePitch, v));
		QCOMPARE(v, 25.f);

		gui::setStepValue(&clip, 0, StepProperty::FinePitch, 0.f);
		QVERIFY(!note->hasDetuningInfo());
	}

	//! A shifted step stays the same step: found, shown, removable
	void testShiftKeepsStep()
	{
		using namespace lmms;
		MidiClip clip(m_track);
		Note* note = clip.addStepNote(4);
		const tick_t stepStart = TimePos::stepPosition(4).getTicks();
		const tick_t stepLength = TimePos::stepPosition(1).getTicks();

		gui::setStepValue(&clip, 4, StepProperty::Shift, 50.f);
		QVERIFY(note->pos().getTicks() > stepStart);
		QVERIFY(note->pos().getTicks() < stepStart + stepLength);
		QCOMPARE(clip.noteAtStep(4), note);
		QVERIFY(clip.noteAtStep(5) == nullptr);

		// 100 % is 99 % of a step: still inside the step
		gui::setStepValue(&clip, 4, StepProperty::Shift, 100.f);
		QCOMPARE(note->pos().getTicks(), stepStart + stepLength - 1);
		QCOMPARE(clip.noteAtStep(4), note);

		clip.setStep(4, false);
		QVERIFY(clip.noteAtStep(4) == nullptr);
	}

	//! Saved in the project as plain note data: a reload finds the same steps and values
	void testSaveLoad()
	{
		using namespace lmms;
		MidiClip source(m_track);
		source.addStepNote(3);
		gui::setStepValue(&source, 3, StepProperty::Velocity, 60.f);
		gui::setStepValue(&source, 3, StepProperty::Pan, 30.f);
		gui::setStepValue(&source, 3, StepProperty::Note, 64.f);
		gui::setStepValue(&source, 3, StepProperty::FinePitch, -20.f);
		gui::setStepValue(&source, 3, StepProperty::Shift, 50.f);

		QDomDocument doc;
		QDomElement parent = doc.createElement("test");
		const QDomElement saved = source.saveState(doc, parent);

		MidiClip loaded(m_track);
		loaded.restoreState(saved);
		const StepProperty all[] = {StepProperty::Velocity, StepProperty::Pan, StepProperty::Note,
			StepProperty::FinePitch, StepProperty::Shift};
		for (StepProperty p : all)
		{
			float before = 0;
			float after = 0;
			QVERIFY(gui::stepValue(&source, 3, p, before));
			QVERIFY(gui::stepValue(&loaded, 3, p, after));
			QCOMPARE(after, before);
		}
	}

	//! Hint bar texts
	void testTexts()
	{
		using namespace lmms::gui;
		// Piano roll names: key 69 = A4 (440 Hz), 60 = C4
		QCOMPARE(stepValueText(StepProperty::Note, lmms::DefaultKey), QString("A4"));
		QCOMPARE(stepValueText(StepProperty::Note, 61), QString("C#4"));
		QCOMPARE(stepValueText(StepProperty::Velocity, 78), QString("78%"));
		QCOMPARE(stepValueText(StepProperty::Pan, -25), QString("25% left"));
		QCOMPARE(stepValueText(StepProperty::Pan, 0), QString("centered"));
		QCOMPARE(stepValueText(StepProperty::FinePitch, 12), QString("+12 cents"));
	}
};

QTEST_GUILESS_MAIN(StepPropertiesTest)
#include "StepPropertiesTest.moc"
