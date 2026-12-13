/*
 * ChannelGroupTest.cpp - FL channel groups: saved in projects, not in presets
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

#include "AutomationTrack.h"
#include "Engine.h"
#include "Song.h"

class ChannelGroupTest : public QObject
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

	//! A project remembers the group of each track
	void testSavedInProject()
	{
		using namespace lmms;
		AutomationTrack source(Engine::getSong());
		source.setChannelGroup("Drums");

		QDomDocument doc;
		QDomElement element = doc.createElement("track");
		source.saveSettings(doc, element);
		QCOMPARE(element.attribute("flgroup"), QString("Drums"));

		AutomationTrack target(Engine::getSong());
		target.loadSettings(element);
		QCOMPARE(target.channelGroup(), QString("Drums"));
	}

	//! A track without group writes nothing: old LMMS versions see the same file
	void testNoGroupNoAttribute()
	{
		using namespace lmms;
		AutomationTrack source(Engine::getSong());

		QDomDocument doc;
		QDomElement element = doc.createElement("track");
		source.saveSettings(doc, element);
		QVERIFY(!element.hasAttribute("flgroup"));
	}

	//! A preset neither carries nor clears a group
	void testPresetKeepsTrackGroup()
	{
		using namespace lmms;
		AutomationTrack source(Engine::getSong());
		source.setChannelGroup("Drums");

		QDomDocument doc;
		QDomElement element = doc.createElement("preset");
		source.savePreset(doc, element);
		QVERIFY(!element.hasAttribute("flgroup"));

		AutomationTrack target(Engine::getSong());
		target.setChannelGroup("Bass");
		target.loadPreset(element);
		QCOMPARE(target.channelGroup(), QString("Bass"));
	}
};

QTEST_GUILESS_MAIN(ChannelGroupTest)
#include "ChannelGroupTest.moc"
