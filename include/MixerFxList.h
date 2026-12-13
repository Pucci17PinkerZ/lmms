/*
 * MixerFxList.h - effects of a mixer track, listed under it (FL Extra large view)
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

#ifndef LMMS_GUI_MIXER_FX_LIST_H
#define LMMS_GUI_MIXER_FX_LIST_H

#include <QPointer>
#include <QVector>
#include <QWidget>

namespace lmms::gui
{

class EffectRackView;

//! FL mixer, Extra large view: the effects in use on the track, under it.
//! Click an effect to open it; right-click it to move it up or down or remove
//! it; right-click the empty slot to add an effect. The full rack of the
//! selected track stays on the right of the mixer.
class MixerFxList : public QWidget
{
	Q_OBJECT
	Q_PROPERTY(QColor textColor MEMBER m_textColor)
	Q_PROPERTY(QColor dimTextColor MEMBER m_dimTextColor)
	Q_PROPERTY(QColor slotColor MEMBER m_slotColor)
	Q_PROPERTY(QColor hoverColor MEMBER m_hoverColor)
public:
	MixerFxList(EffectRackView* rack, QWidget* parent);

	static constexpr int RowHeight = 14;
	static constexpr int Rows = 6;

protected:
	void paintEvent(QPaintEvent* event) override;
	void mousePressEvent(QMouseEvent* event) override;
	void mouseMoveEvent(QMouseEvent* event) override;
	void leaveEvent(QEvent* event) override;

private:
	int rowAt(int y) const;     //!< -1: none
	int shownEffects() const;   //!< effects with a row of their own
	bool isEmptySlot(int row) const;
	void effectMenu(int index, const QPoint& globalPos);
	void describe(int row);
	void checkBypass();         //!< repaint when an effect is switched on or off

	QPointer<EffectRackView> m_rack;
	QVector<bool> m_enabled;
	int m_hover = -1;

	QColor m_textColor;
	QColor m_dimTextColor;
	QColor m_slotColor;
	QColor m_hoverColor;
};

} // namespace lmms::gui

#endif // LMMS_GUI_MIXER_FX_LIST_H
