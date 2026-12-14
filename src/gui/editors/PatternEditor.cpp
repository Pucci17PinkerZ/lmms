/*
 * PatternEditor.cpp - basic main-window for editing patterns
 *
 * Copyright (c) 2004-2008 Tobias Doerffel <tobydox/at/users.sourceforge.net>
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

#include "PatternEditor.h"

#include <QAction>
#include <QMenu>
#include <QToolButton>
#include <functional>
#include <QVBoxLayout>

#include "ClipView.h"
#include "ComboBox.h"
#include "DataFile.h"
#include "DeprecationHelper.h"
#include "embed.h"
#include "GraphEditor.h"
#include "KeyboardMode.h"
#include "MainWindow.h"
#include "ChannelCommands.h"
#include "ChannelRackTools.h"
#include "PatternCommands.h"
#include "ChannelGroups.h"
#include "PatternColorButton.h"
#include "PatternRackBar.h"
#include "PatternStore.h"
#include "PatternTrack.h"
#include "ShortcutManager.h"
#include "Song.h"
#include "StepEdit.h"
#include "StringPairDrag.h"
#include "TimeLineWidget.h"
#include "TrackSelection.h"
#include "TrackView.h"

#include "MidiClip.h"


namespace lmms::gui
{


PatternEditor::PatternEditor(PatternStore* ps) :
	TrackContainerView(ps),
	m_ps(ps),
	m_trackHeadWidth(ConfigManager::inst()->value("ui", "compacttrackbuttons").toInt() == 1
		? DEFAULT_SETTINGS_WIDGET_WIDTH_COMPACT + TRACK_OP_WIDTH_COMPACT
		: DEFAULT_SETTINGS_WIDGET_WIDTH + TRACK_OP_WIDTH),
	m_maxClipLength(TimePos::ticksPerBar())
{
	setModel(ps);

	m_timeLine = new TimeLineWidget(m_trackHeadWidth, 32, pixelsPerBar(),
		Engine::getSong()->getTimeline(Song::PlayMode::Pattern),
		m_currentPosition, this
	);
	connect(m_timeLine->timeline(), &Timeline::positionChanged, this, &PatternEditor::updatePosition);
	static_cast<QVBoxLayout*>(layout())->insertWidget(0, m_timeLine);

	connect(m_ps, &PatternStore::trackUpdated,
		this, &PatternEditor::updateMaxSteps);

	setFocusPolicy(Qt::StrongFocus);
	setFocus();
}




void PatternEditor::addSteps()
{
	makeSteps( false );
}

void PatternEditor::cloneSteps()
{
	makeSteps( true );
}




void PatternEditor::removeSteps()
{
	const TrackContainer::TrackList& tl = model()->tracks();

	for (const auto& track : tl)
	{
		if (track->type() == Track::Type::Instrument)
		{
			auto p = static_cast<MidiClip*>(track->getClip(m_ps->currentPattern()));
			p->removeSteps();
		}
	}
	updateMaxSteps();
}




void PatternEditor::addSampleTrack()
{
	(void) Track::create( Track::Type::Sample, model() );
}




void PatternEditor::addAutomationTrack()
{
	(void) Track::create( Track::Type::Automation, model() );
}




void PatternEditor::removeViewsForPattern(int pattern)
{
	for( TrackView* view : trackViews() )
	{
		view->getTrackContentWidget()->removeClipView(pattern);
	}
}



void PatternEditor::saveSettings(QDomDocument& doc, QDomElement& element)
{
	MainWindow::saveWidgetState( parentWidget(), element );
}

void PatternEditor::loadSettings(const QDomElement& element)
{
	MainWindow::restoreWidgetState(parentWidget(), element);
	updateMaxSteps();
}




void PatternEditor::dropEvent(QDropEvent* de)
{
	QString type = StringPairDrag::decodeKey( de );
	QString value = StringPairDrag::decodeValue( de );

	if( type.left( 6 ) == "track_" )
	{
		DataFile dataFile( value.toUtf8() );
		Track * t = Track::create( dataFile.content().firstChild().toElement(), model() );

		// Ensure pattern clips exist
		bool hasValidPatternClips = false;
		if (t->getClips().size() == static_cast<std::size_t>(m_ps->numOfPatterns()))
		{
			hasValidPatternClips = true;
			for (auto i = std::size_t{0}; i < t->getClips().size(); ++i)
			{
				if (t->getClips()[i]->startPosition() != TimePos(i, 0))
				{
					hasValidPatternClips = false;
					break;
				}
			}
		}
		if (!hasValidPatternClips)
		{
			t->deleteClips();
			t->createClipsForPattern(m_ps->numOfPatterns() - 1);
		}
		m_ps->updateAfterTrackAdd();

		de->accept();
	}
	else
	{
		TrackContainerView::dropEvent( de );
	}
	updateMaxSteps();
}


void PatternEditor::resizeEvent(QResizeEvent* re)
{
	updatePixelsPerBar();
}


void PatternEditor::focusTrack(Track* track)
{
	TrackSelection::inst()->setCurrent(track);
	emit trackFocused(track);
}




void PatternEditor::updatePosition()
{
	//realignTracks();
	for (const auto& trackView : trackViews())
	{
		trackView->update();
	}
	emit positionChanged(m_currentPosition);
}

void PatternEditor::updatePixelsPerBar()
{
	setPixelsPerBar(m_maxClipLength != 0
		? (width() - m_trackHeadWidth) * TimePos::ticksPerBar() / m_maxClipLength
		: (width() - m_trackHeadWidth));
	m_timeLine->setPixelsPerBar(pixelsPerBar());
}

void PatternEditor::updateMaxSteps()
{
	const TrackContainer::TrackList& tl = model()->tracks();

	m_maxClipLength = 0;
	for (const auto& track : tl)
	{
		auto clip = track->getClip(m_ps->currentPattern());
		if (track->type() == Track::Type::Automation || track->type() == Track::Type::Sample)
		{
			// The length of automation and sample clips is updated to match the pattern length.
			clip->updateLength();
		}
		m_maxClipLength = std::max(m_maxClipLength, static_cast<tick_t>(clip->length()));
	}
	updatePixelsPerBar();
}


void PatternEditor::makeSteps( bool clone )
{
	const TrackContainer::TrackList& tl = model()->tracks();

	for (const auto& track : tl)
	{
		if (track->type() == Track::Type::Instrument)
		{
			auto p = static_cast<MidiClip*>(track->getClip(m_ps->currentPattern()));
			if( clone )
			{
				p->cloneSteps();
			} else
			{
				p->addSteps();
			}
		}
	}
	updateMaxSteps();
}

// Creates a clone of the current pattern track with the same content, but no clips in the song editor
// TODO: Avoid repeated code from cloneTrack and clearTrack in TrackOperationsWidget somehow
void PatternEditor::cloneClip()
{
	// Get the current PatternTrack id
	auto ps = static_cast<PatternStore*>(model());
	const int currentPattern = ps->currentPattern();

	PatternTrack* pt = PatternTrack::findPatternTrack(currentPattern);

	if (pt)
	{
		// Clone the track
		Track* newTrack = pt->clone();
		ps->setCurrentPattern(static_cast<PatternTrack*>(newTrack)->patternIndex());

		// Track still have the clips which is undesirable in this case, clear the track
		newTrack->lock();
		newTrack->deleteClips();
		newTrack->unlock();
	}
}




PatternEditorWindow::PatternEditorWindow(PatternStore* ps) :
	Editor(false),
	m_editor(new PatternEditor(ps))
{
	setWindowIcon(embed::getIconPixmap("pattern_track_btn"));
	setWindowTitle(tr("Pattern Editor"));

	// Tracks, then the "+ / -" bar under them (FL channel rack)
	auto central = new QWidget(this);
	auto centralLayout = new QVBoxLayout(central);
	centralLayout->setContentsMargins(0, 0, 0, 0);
	centralLayout->setSpacing(0);
	centralLayout->addWidget(m_editor, 1);
	centralLayout->addWidget(new PatternRackBar(ps, central));
	setCentralWidget(central);
	ChannelGroups::inst()->setEditor(m_editor);

	// FL: PgUp / PgDn show the previous / next channel group
	auto nextGroup = new QAction(this);
	nextGroup->setShortcut(Qt::Key_PageDown);
	nextGroup->setShortcutContext(Qt::WidgetWithChildrenShortcut);
	connect(nextGroup, &QAction::triggered, ChannelGroups::inst(), &ChannelGroups::next);
	addAction(nextGroup);
	auto prevGroup = new QAction(this);
	prevGroup->setShortcut(Qt::Key_PageUp);
	prevGroup->setShortcutContext(Qt::WidgetWithChildrenShortcut);
	connect(prevGroup, &QAction::triggered, ChannelGroups::inst(), &ChannelGroups::previous);
	addAction(prevGroup);

	// FL channel keys, for the selected channels (or the one clicked last): copy, cut and
	// paste the steps, rotate them. Only while the pattern editor has the focus.
	const auto channelKey = [this](const QKeySequence& keys, auto command) {
		auto action = new QAction(this);
		action->setShortcut(keys);
		action->setShortcutContext(Qt::WidgetWithChildrenShortcut);
		connect(action, &QAction::triggered, this, [this, command]() { command(TrackSelection::inst()->targets(m_editor)); });
		addAction(action);
	};
	channelKey(keySequence(Qt::CTRL, Qt::Key_C), [](const QList<Track*>& t) { StepEdit::copy(t); });
	channelKey(keySequence(Qt::CTRL, Qt::Key_X), [](const QList<Track*>& t) { StepEdit::cut(t); });
	channelKey(keySequence(Qt::CTRL, Qt::Key_V), [](const QList<Track*>& t) { StepEdit::paste(t); });
	channelKey(keySequence(Qt::SHIFT, Qt::CTRL, Qt::Key_Left), [](const QList<Track*>& t) { StepEdit::rotate(t, -1); });
	channelKey(keySequence(Qt::SHIFT, Qt::CTRL, Qt::Key_Right), [](const QList<Track*>& t) { StepEdit::rotate(t, 1); });
	channelKey(keySequence(Qt::ALT, Qt::Key_Delete), [this](const QList<Track*>& t) { ChannelCommands::remove(t, this); });
	channelKey(keySequence(Qt::CTRL, Qt::Key_L), [](const QList<Track*>& t) { ChannelRackTools::assignFreeMixerTracks(t); });
	channelKey(keySequence(Qt::ALT, Qt::Key_G), [this](const QList<Track*>& t) { ChannelCommands::group(t, this); });

	// FL: arrows choose the channel above / below, Shift adds it to the selection
	const auto localKey = [this](const QKeySequence& keys, std::function<void()> fn) {
		auto action = new QAction(this);
		action->setShortcut(keys);
		action->setShortcutContext(Qt::WidgetWithChildrenShortcut);
		connect(action, &QAction::triggered, this, fn);
		addAction(action);
		return action;
	};
	localKey(QKeySequence(Qt::Key_Up), []() { ChannelCommands::selectNeighbour(true, false); });
	localKey(QKeySequence(Qt::Key_Down), []() { ChannelCommands::selectNeighbour(false, false); });
	localKey(keySequence(Qt::SHIFT, Qt::Key_Up), []() { ChannelCommands::selectNeighbour(true, true); });
	localKey(keySequence(Qt::SHIFT, Qt::Key_Down), []() { ChannelCommands::selectNeighbour(false, true); });
	// FL Patterns menu: Shift+Ctrl+Up / Down move the current pattern (here: the piano roll keeps those keys)
	localKey(keySequence(Qt::SHIFT, Qt::CTRL, Qt::Key_Up), []() { PatternCommands::moveCurrent(true); });
	localKey(keySequence(Qt::SHIFT, Qt::CTRL, Qt::Key_Down), []() { PatternCommands::moveCurrent(false); });

	// FL: 1..9, 0 mute the first ten channels, when the typing keyboard is not a piano (Ctrl+T)
	QList<QAction*> muteKeys;
	const Qt::Key digits[10] = {Qt::Key_1, Qt::Key_2, Qt::Key_3, Qt::Key_4, Qt::Key_5, Qt::Key_6, Qt::Key_7,
		Qt::Key_8, Qt::Key_9, Qt::Key_0};
	for (int i = 0; i < 10; ++i)
	{
		muteKeys.append(localKey(QKeySequence(digits[i]), [i]() { ChannelCommands::toggleMute(i); }));
	}
	const auto enableMuteKeys = [muteKeys](bool typingToPiano) {
		for (QAction* a : muteKeys) { a->setEnabled(!typingToPiano); }
	};
	enableMuteKeys(KeyboardMode::inst()->typingToPiano());
	connect(KeyboardMode::inst(), &KeyboardMode::changed, this, enableMuteKeys);

	setAcceptDrops(true);
	m_toolBar->setAcceptDrops(true);
	connect(m_toolBar, SIGNAL(dragEntered(QDragEnterEvent*)), m_editor, SLOT(dragEnterEvent(QDragEnterEvent*)));
	connect(m_toolBar, SIGNAL(dropped(QDropEvent*)), m_editor, SLOT(dropEvent(QDropEvent*)));

	// TODO: Use style sheet
	if (ConfigManager::inst()->value("ui", "compacttrackbuttons").toInt())
	{
		setMinimumWidth(TRACK_OP_WIDTH_COMPACT + DEFAULT_SETTINGS_WIDGET_WIDTH_COMPACT + 2 * ClipView::BORDER_WIDTH + 384);
	}
	else
	{
		setMinimumWidth(TRACK_OP_WIDTH + DEFAULT_SETTINGS_WIDGET_WIDTH + 2 * ClipView::BORDER_WIDTH + 384);
	}

	m_playAction->setToolTip(tr("Play/pause current pattern (Space)"));
	m_stopAction->setToolTip(tr("Stop playback of current pattern (Space)"));


	// Pattern selector
	DropToolBar* patternSelectionToolBar = addDropToolBarToTop(tr("Pattern selector"));

	m_patternComboBox = new ComboBox(m_toolBar);
	m_patternComboBox->setFixedSize(200, ComboBox::DEFAULT_HEIGHT);
	m_patternComboBox->setModel(&ps->m_patternComboBoxModel);

	patternSelectionToolBar->addWidget(m_patternComboBox);
	patternSelectionToolBar->addWidget(new PatternColorButton(ps, &ps->m_patternComboBoxModel, m_toolBar));


	// Track actions
	DropToolBar *trackAndStepActionsToolBar = addDropToolBarToTop(tr("Track and step actions"));


	trackAndStepActionsToolBar->addAction(embed::getIconPixmap("add_pattern_track"), tr("New pattern"),
						Engine::getSong(), SLOT(addPatternTrack()));
	trackAndStepActionsToolBar->addAction(embed::getIconPixmap("clone_pattern_track_clip"), tr("Clone pattern"),
						m_editor, SLOT(cloneClip()));
	trackAndStepActionsToolBar->addAction(embed::getIconPixmap("add_sample_track"),	tr("Add sample-track"),
						m_editor, SLOT(addSampleTrack()));
	trackAndStepActionsToolBar->addAction(embed::getIconPixmap("add_automation"), tr("Add automation-track"),
						m_editor, SLOT(addAutomationTrack()));

	auto stretch = new QWidget(m_toolBar);
	stretch->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
	trackAndStepActionsToolBar->addWidget(stretch);


	// FL: the Channel Rack menu, top left of the window (rule R3)
	auto rackMenu = new QMenu(this);
	rackMenu->setObjectName("channelRackMenu");
	connect(rackMenu, &QMenu::aboutToShow, this, [this, rackMenu]() { ChannelRackTools::fillMenu(rackMenu, this); });
	auto rackMenuButton = new QToolButton(m_toolBar);
	rackMenuButton->setObjectName("channelRackMenuButton");
	rackMenuButton->setIcon(embed::getIconPixmap("menu"));
	rackMenuButton->setToolTip(tr("Channel rack menu: add, select unused, sort, transpose, free mixer tracks"));
	rackMenuButton->setPopupMode(QToolButton::InstantPopup);
	rackMenuButton->setMenu(rackMenu);
	m_toolBar->insertWidget(m_toolBar->actions().value(0), rackMenuButton);

	// FL graph editor (Ctrl+K): note, velocity, pan, fine pitch and shift of each step,
	// right under the chosen track
	m_graphEditor = new GraphEditor(m_editor);
	QAction* graphAction = ShortcutManager::inst()->add("pattern.graphEditor",
		tr("Graph editor (values of each step)"), tr("Patterns"), keySequence(Qt::CTRL, Qt::Key_K), this,
		[this]() { m_graphEditor->toggle(); }, embed::getIconPixmap("graph_editor"));
	graphAction->setCheckable(true);
	connect(m_graphEditor, &GraphEditor::openChanged, graphAction, &QAction::setChecked);
	trackAndStepActionsToolBar->addAction(graphAction);

	// Step actions
	trackAndStepActionsToolBar->addAction(embed::getIconPixmap("step_btn_remove"), tr("Remove steps"),
						m_editor, SLOT(removeSteps()));
	trackAndStepActionsToolBar->addAction(embed::getIconPixmap("step_btn_add"), tr("Add steps"),
						m_editor, SLOT(addSteps()));
	trackAndStepActionsToolBar->addAction( embed::getIconPixmap("step_btn_duplicate"), tr("Clone Steps"),
						m_editor, SLOT(cloneSteps()));

	connect(&ps->m_patternComboBoxModel, SIGNAL(dataChanged()),
			m_editor, SLOT(updatePosition()));
	connect(&ps->m_patternComboBoxModel, &ComboBoxModel::dataChanged, m_editor, &PatternEditor::updateMaxSteps);

	auto viewNext = new QAction(this);
	connect(viewNext, SIGNAL(triggered()), m_patternComboBox, SLOT(selectNext()));
	viewNext->setShortcut(Qt::Key_Plus);
	addAction(viewNext);

	auto viewPrevious = new QAction(this);
	connect(viewPrevious, SIGNAL(triggered()), m_patternComboBox, SLOT(selectPrevious()));
	viewPrevious->setShortcut(Qt::Key_Minus);
	addAction(viewPrevious);
}


QSize PatternEditorWindow::sizeHint() const
{
	return {minimumWidth() + 10, 300};
}


void PatternEditorWindow::play()
{
	if (Engine::getSong()->playMode() != Song::PlayMode::Pattern)
	{
		Engine::getSong()->playPattern();
	}
	else
	{
		Engine::getSong()->togglePause();
	}
}


void PatternEditorWindow::stop()
{
	Engine::getSong()->stop();
}


} // namespace lmms::gui
