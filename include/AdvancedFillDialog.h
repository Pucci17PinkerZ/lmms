/*
 * AdvancedFillDialog.h - FL advanced fill tool for a channel's steps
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

#ifndef LMMS_GUI_ADVANCED_FILL_DIALOG_H
#define LMMS_GUI_ADVANCED_FILL_DIALOG_H

#include <QDialog>
#include <QPair>
#include <QPointer>
#include <QVector>

class QComboBox;
class QDial;
class QLabel;
class QSpinBox;

namespace lmms
{
class MidiClip;
class Track;
}

namespace lmms::gui
{

class StepRing;

//! FL manual, Channel Rack > Advanced Fill Tool: a ring of steps, a rotation knob, and
//! the Manual / Fill every / Euclidean sequences with their length and step count. The
//! channel's steps change live; Reset gives one channel its steps back, All every one,
//! Cancel too. Opened from the channel button menu.
class AdvancedFillDialog : public QDialog
{
	Q_OBJECT
public:
	static void open(Track* track, QWidget* parent);

	void accept() override;
	void reject() override;

private:
	enum Mode { Manual, FillEvery, Euclidean };

	AdvancedFillDialog(Track* track, QWidget* parent);
	MidiClip* clip() const;
	void setChannel(Track* track);
	void remember(Track* track);
	void regenerate();
	void ringClicked(int step);
	void dice();
	void resetChannel(Track* track);
	void resetAll();

	QPointer<Track> m_track;
	QVector<QPair<QPointer<Track>, QVector<bool>>> m_originals;
	QVector<bool> m_base; //!< the sequence before rotation
	bool m_updating = false;

	QComboBox* m_channel;
	QComboBox* m_mode;
	QSpinBox* m_length;
	QSpinBox* m_count;
	QLabel* m_countLabel;
	QDial* m_rotate;
	StepRing* m_ring;
};

} // namespace lmms::gui

#endif // LMMS_GUI_ADVANCED_FILL_DIALOG_H
