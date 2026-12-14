/*
 * AdvancedFillDialog.cpp - FL advanced fill tool for a channel's steps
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

#include "AdvancedFillDialog.h"

#include <QComboBox>
#include <QDial>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>
#include <algorithm>

#include "ChannelCommands.h"
#include "Engine.h"
#include "MidiClip.h"
#include "PatternEditor.h"
#include "Song.h"
#include "StepEdit.h"
#include "StepFill.h"
#include "StepRing.h"
#include "Track.h"
#include "TrackView.h"

namespace lmms::gui
{

void AdvancedFillDialog::open(Track* track, QWidget* parent)
{
	if (!StepEdit::currentClip(track)) { return; }
	auto dialog = new AdvancedFillDialog(track, parent);
	dialog->setAttribute(Qt::WA_DeleteOnClose);
	dialog->show();
}


AdvancedFillDialog::AdvancedFillDialog(Track* track, QWidget* parent) :
	QDialog(parent),
	m_channel(new QComboBox(this)),
	m_mode(new QComboBox(this)),
	m_length(new QSpinBox(this)),
	m_count(new QSpinBox(this)),
	m_countLabel(new QLabel(this)),
	m_rotate(new QDial(this)),
	m_ring(new StepRing(this))
{
	setObjectName("advancedFillDialog");
	setWindowTitle(tr("Advanced fill"));

	// Channels of the pattern editor, in their order
	if (PatternEditor* editor = ChannelCommands::editor())
	{
		for (TrackView* view : editor->trackViews())
		{
			if (StepEdit::currentClip(view->getTrack())) { m_channel->addItem(view->getTrack()->name(), QVariant::fromValue<void*>(view->getTrack())); }
		}
	}
	m_mode->addItems({tr("Manual"), tr("Fill every"), tr("Euclidean")});
	m_length->setRange(1, 64);
	m_count->setRange(0, 64);
	m_rotate->setWrapping(true);
	m_rotate->setNotchesVisible(true);
	m_rotate->setFixedSize(64, 64);
	m_rotate->setToolTip(tr("Rotate the steps"));

	auto form = new QFormLayout;
	form->addRow(tr("Channel"), m_channel);
	form->addRow(tr("Sequence"), m_mode);
	form->addRow(tr("Sequence length"), m_length);
	form->addRow(m_countLabel, m_count);
	form->addRow(tr("Rotate"), m_rotate);

	auto dice = new QPushButton(tr("Dice"), this);
	dice->setToolTip(tr("Random steps, as many as now"));
	auto play = new QPushButton(tr("Play / stop"), this);
	auto solo = new QPushButton(tr("Solo"), this);
	solo->setCheckable(true);
	auto reset = new QPushButton(tr("Reset"), this);
	reset->setToolTip(tr("Give this channel its steps back"));
	auto all = new QPushButton(tr("All"), this);
	all->setToolTip(tr("Give every channel changed here its steps back"));
	auto tools = new QHBoxLayout;
	for (QPushButton* b : {dice, play, solo, reset, all}) { tools->addWidget(b); }

	auto buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
	auto top = new QHBoxLayout;
	top->addWidget(m_ring, 1);
	top->addLayout(form);
	auto layout = new QVBoxLayout(this);
	layout->addLayout(top);
	layout->addLayout(tools);
	layout->addWidget(buttons);

	connect(m_channel, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int i) {
		setChannel(static_cast<Track*>(m_channel->itemData(i).value<void*>()));
	});
	connect(m_mode, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this]() {
		m_countLabel->setText(m_mode->currentIndex() == FillEvery ? tr("Every (steps)") : tr("Step count"));
		regenerate();
	});
	for (QSpinBox* box : {m_length, m_count}) { connect(box, QOverload<int>::of(&QSpinBox::valueChanged), this, &AdvancedFillDialog::regenerate); }
	connect(m_rotate, &QDial::valueChanged, this, &AdvancedFillDialog::regenerate);
	connect(m_ring, &StepRing::stepClicked, this, &AdvancedFillDialog::ringClicked);
	connect(dice, &QPushButton::clicked, this, &AdvancedFillDialog::dice);
	connect(play, &QPushButton::clicked, this, []() {
		if (Engine::getSong()->isPlaying()) { Engine::getSong()->stop(); }
		else { Engine::getSong()->playPattern(); }
	});
	connect(solo, &QPushButton::toggled, this, [this](bool on) { if (m_track) { m_track->setSolo(on); } });
	connect(reset, &QPushButton::clicked, this, [this]() { resetChannel(m_track); });
	connect(all, &QPushButton::clicked, this, &AdvancedFillDialog::resetAll);
	connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
	connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

	m_countLabel->setText(tr("Step count"));
	m_channel->setCurrentIndex(std::max(0, m_channel->findData(QVariant::fromValue<void*>(track))));
	setChannel(track);
}


MidiClip* AdvancedFillDialog::clip() const
{
	return StepEdit::currentClip(m_track);
}


void AdvancedFillDialog::remember(Track* track)
{
	for (const auto& [t, steps] : m_originals) { if (t == track) { return; } }
	MidiClip* c = StepEdit::currentClip(track);
	if (!c) { return; }
	c->addJournalCheckPoint(); // undo after OK gives the steps back too
	m_originals.append({track, StepFill::read(c)});
}


void AdvancedFillDialog::setChannel(Track* track)
{
	if (!track) { return; }
	m_track = track;
	remember(track);
	m_base = StepFill::read(clip());
	m_updating = true;
	m_mode->setCurrentIndex(Manual);
	m_length->setValue(std::max(1, static_cast<int>(m_base.size())));
	m_count->setValue(static_cast<int>(std::count(m_base.begin(), m_base.end(), true)));
	m_rotate->setRange(0, std::max(0, static_cast<int>(m_base.size()) - 1));
	m_rotate->setValue(0);
	m_updating = false;
	m_ring->setEditable(true);
	m_ring->setSteps(m_base);
}


void AdvancedFillDialog::regenerate()
{
	if (m_updating || !clip()) { return; }
	const int length = m_length->value();
	switch (m_mode->currentIndex())
	{
		case FillEvery: m_base = StepFill::fillEvery(std::max(1, m_count->value()), length); break;
		case Euclidean: m_base = StepFill::euclidean(m_count->value(), length); break;
		default: m_base.resize(length); break; // manual: keep the clicked steps
	}
	m_ring->setEditable(m_mode->currentIndex() == Manual);
	m_rotate->setRange(0, std::max(0, length - 1));
	const QVector<bool> sequence = StepFill::rotated(m_base, m_rotate->value());
	m_ring->setSteps(sequence);
	StepFill::write(clip(), sequence);
}


void AdvancedFillDialog::ringClicked(int step)
{
	if (m_base.isEmpty()) { return; }
	const int index = ((step - m_rotate->value()) % m_base.size() + m_base.size()) % m_base.size();
	m_base[index] = !m_base[index];
	regenerate();
}


void AdvancedFillDialog::dice()
{
	const int pulses = std::max(1, static_cast<int>(std::count(m_base.begin(), m_base.end(), true)));
	m_updating = true;
	m_mode->setCurrentIndex(Manual);
	m_rotate->setValue(0);
	m_updating = false;
	m_base = StepFill::random(pulses, m_length->value());
	regenerate();
}


void AdvancedFillDialog::resetChannel(Track* track)
{
	for (const auto& [t, steps] : m_originals)
	{
		if (t != track || !t) { continue; }
		StepFill::write(StepEdit::currentClip(t), steps);
		if (t == m_track) { setChannel(t); }
	}
}


void AdvancedFillDialog::resetAll()
{
	for (const auto& entry : m_originals) { resetChannel(entry.first); }
}


void AdvancedFillDialog::accept()
{
	if (m_track && m_track->isSolo()) { m_track->setSolo(false); }
	QDialog::accept();
}


void AdvancedFillDialog::reject()
{
	resetAll();
	if (m_track && m_track->isSolo()) { m_track->setSolo(false); }
	QDialog::reject();
}

} // namespace lmms::gui
