/*
 * ChannelSelector.h - FL channel selector LED on pattern editor tracks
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

#ifndef LMMS_GUI_CHANNEL_SELECTOR_H
#define LMMS_GUI_CHANNEL_SELECTOR_H

#include <QHash>
#include <QObject>
#include <QPointer>

namespace lmms::gui
{

class FadeButton;
class TrackView;

//! FL manual, Channel Rack > Channel Selector: the LED right before the steps.
//! Left click: this channel alone. Right click: add or remove it. Right drag: several.
//! Double click: all. Its border lights when the channel is selected; the inside still
//! flashes with the notes (LMMS activity LED).
class ChannelSelector : public QObject
{
	Q_OBJECT
public:
	static ChannelSelector* inst();

	//! Turn the activity LED of a pattern editor track into its selector
	void install(FadeButton* led, TrackView* view);

protected:
	bool eventFilter(QObject* watched, QEvent* event) override;

private:
	ChannelSelector();
	void refresh(); //!< borders from the selection

	QHash<QObject*, QPointer<TrackView>> m_leds;
	bool m_dragging = false;
	bool m_dragSelects = true;
};

} // namespace lmms::gui

#endif // LMMS_GUI_CHANNEL_SELECTOR_H
