/*
 * GraphEditor.cpp - FL-style per-step value editor under a pattern editor track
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

#include "GraphEditor.h"

#include <QButtonGroup>
#include <QCoreApplication>
#include <QEvent>
#include <QHBoxLayout>
#include <QPainter>
#include <QStyleOption>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>
#include <algorithm>

#include "ClipView.h"
#include "Engine.h"
#include "GraphBars.h"
#include "MidiClip.h"
#include "PatternEditor.h"
#include "PatternStore.h"
#include "StepProperties.h"
#include "Track.h"
#include "TrackContentWidget.h"
#include "TrackSelection.h"
#include "TrackView.h"

namespace lmms::gui
{

namespace
{
constexpr int TabWidth = 88;
constexpr int TabHeight = 20;
constexpr int TabMargin = 3;
//! Room for every tab, one under the other (like the FL property list), and the 1 px top/bottom lines
constexpr int EditorHeight = StepPropertyCount * (TabHeight + 1) + 2 * TabMargin + 2;
}


GraphEditor::GraphEditor(PatternEditor* editor) :
	QWidget(editor),
	m_editor(editor),
	m_tabs(new QWidget(this)),
	m_tabGroup(new QButtonGroup(this)),
	m_bars(new GraphBars(this))
{
	setObjectName("graphEditor");
	setFixedHeight(EditorHeight);
	hide();

	auto tabsLayout = new QVBoxLayout(m_tabs);
	tabsLayout->setContentsMargins(TabMargin, TabMargin, TabMargin, TabMargin);
	tabsLayout->setSpacing(1);
	for (int i = 0; i < StepPropertyCount; ++i)
	{
		const StepPropertyInfo& info = stepPropertyInfo(static_cast<StepProperty>(i));
		auto tab = new QToolButton(m_tabs);
		tab->setObjectName("graphEditorTab");
		tab->setText(QCoreApplication::translate("GraphEditor", info.name));
		tab->setToolTip(QCoreApplication::translate("GraphEditor", info.hint));
		tab->setCheckable(true);
		tab->setFocusPolicy(Qt::NoFocus);
		tab->setFixedSize(TabWidth, TabHeight);
		m_tabGroup->addButton(tab, i);
		tabsLayout->addWidget(tab, 0, Qt::AlignRight); // next to the bars
	}
	tabsLayout->addStretch();
	m_tabGroup->button(static_cast<int>(StepProperty::Velocity))->setChecked(true);
	m_bars->setStepProperty(StepProperty::Velocity);
	connect(m_tabGroup, &QButtonGroup::idClicked, this,
		[this](int id) { m_bars->setStepProperty(static_cast<StepProperty>(id)); });

	auto layout = new QHBoxLayout(this);
	layout->setContentsMargins(0, 1, 0, 1); // the theme draws a line above and below
	layout->setSpacing(0);
	layout->addWidget(m_tabs);
	layout->addWidget(m_bars, 1);

	// Another pattern: show its steps. Tracks moved or deleted: follow or close.
	connect(editor, &TrackContainerView::positionChanged, this, [this]() { refresh(); });
	connect(editor, &TrackContainerView::tracksRealigned, this, [this]() {
		if (m_open && !trackView()) { closeEditor(); }
		else { QTimer::singleShot(0, this, &GraphEditor::syncColumns); }
	});
	connect(editor, &PatternEditor::trackFocused, this, &GraphEditor::focusTrack);
}


void GraphEditor::toggle()
{
	if (m_open) { closeEditor(); }
	else { openFor(defaultTrack()); }
	emit openChanged(m_open); // also when there was nothing to open: the button stays in sync
}


void GraphEditor::toggleFor(Track* track)
{
	if (m_open && track == m_track) { closeEditor(); }
	else { openFor(track); }
}


void GraphEditor::openFor(Track* track)
{
	if (!m_editor || !track || track->type() != Track::Type::Instrument) { return; }
	m_track = track;
	m_focus = track;
	TrackView* view = trackView();
	if (!view) { return; }
	m_open = true;
	if (m_watched) { m_watched->removeEventFilter(this); }
	m_watched = view->getTrackContentWidget();
	m_watched->installEventFilter(this);
	m_editor->setTrackFooter(this, view);
	refresh();
	emit openChanged(true);
}


void GraphEditor::closeEditor()
{
	m_open = false;
	if (m_watched) { m_watched->removeEventFilter(this); }
	m_watched = nullptr;
	if (m_editor) { m_editor->setTrackFooter(this, nullptr); }
	refresh();
	emit openChanged(false);
}


void GraphEditor::focusTrack(Track* track)
{
	if (!track || track->type() != Track::Type::Instrument) { return; }
	m_focus = track;
	// FL: the graph editor sits under the selected channel
	if (m_open && track != m_track) { openFor(track); }
}


void GraphEditor::refresh()
{
	MidiClip* clip = nullptr;
	if (m_open && m_track)
	{
		clip = dynamic_cast<MidiClip*>(m_track->getClip(Engine::patternStore()->currentPattern()));
	}
	if (clip != m_bars->clip())
	{
		if (m_bars->clip()) { disconnect(m_bars->clip(), nullptr, this, nullptr); }
		// Steps added or removed: new columns
		if (clip) { connect(clip, &MidiClip::dataChanged, this, &GraphEditor::syncColumns); }
		m_bars->setClip(clip);
	}
	syncColumns();
}


void GraphEditor::syncColumns()
{
	TrackView* view = m_open ? trackView() : nullptr;
	MidiClip* clip = m_bars->clip();
	if (!view || !clip) { m_bars->setColumns({}); return; }

	// The tabs take the room of the track buttons, name and knobs
	TrackContentWidget* content = view->getTrackContentWidget();
	m_tabs->setFixedWidth(content->x());

	// Same geometry as the step buttons painted by the clip (MidiClipView)
	const QWidget* steps = content;
	for (ClipView* clipView : content->findChildren<ClipView*>(QString(), Qt::FindDirectChildrenOnly))
	{
		if (clipView->getClip() == clip && clipView->isVisible()) { steps = clipView; break; }
	}
	// In the track row's coordinates: they are this editor's too (same column of the layout)
	const int border = ClipView::BORDER_WIDTH;
	const int left = steps->mapTo(view, QPoint(border, 0)).x();
	const int width = steps->width() - 2 * border;
	const int count = std::max(1, clip->steps());
	QVector<QPair<int, int>> columns;
	for (int i = 0; i < count; ++i)
	{
		columns.append({left + i * width / count, width / count});
	}
	m_bars->setColumns(columns);
}


TrackView* GraphEditor::trackView() const
{
	if (!m_editor || !m_track) { return nullptr; }
	for (TrackView* view : m_editor->trackViews())
	{
		if (view->getTrack() == m_track) { return view; }
	}
	return nullptr;
}


Track* GraphEditor::defaultTrack() const
{
	if (!m_editor) { return nullptr; }
	const auto usable = [this](Track* track) {
		if (!track || track->type() != Track::Type::Instrument) { return false; }
		for (TrackView* view : m_editor->trackViews())
		{
			if (view->getTrack() == track) { return !view->isFilteredOut(); }
		}
		return false;
	};
	// The last clicked track, else the selection, else the first track shown
	if (usable(m_focus)) { return m_focus; }
	for (Track* track : TrackSelection::inst()->tracks(m_editor)) { if (usable(track)) { return track; } }
	for (TrackView* view : m_editor->trackViews()) { if (usable(view->getTrack())) { return view->getTrack(); } }
	return nullptr;
}


bool GraphEditor::eventFilter(QObject* watched, QEvent* event)
{
	if (watched == m_watched && (event->type() == QEvent::Resize || event->type() == QEvent::Move))
	{
		// After the clip views took their new size
		QTimer::singleShot(0, this, &GraphEditor::syncColumns);
	}
	return QWidget::eventFilter(watched, event);
}


void GraphEditor::resizeEvent(QResizeEvent* event)
{
	QWidget::resizeEvent(event);
	syncColumns();
}


void GraphEditor::paintEvent(QPaintEvent*)
{
	// Lets the theme paint the background of this plain widget
	QStyleOption option;
	option.initFrom(this);
	QPainter p(this);
	style()->drawPrimitive(QStyle::PE_Widget, &option, &p, this);
}

} // namespace lmms::gui
