/*
 * ControlStyle.h - user choice of knob and fader looks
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


#ifndef LMMS_GUI_CONTROL_STYLE_H
#define LMMS_GUI_CONTROL_STYLE_H

#include <QColor>
#include <QLineF>
#include <QPointF>
#include <QStringList>

class QPainter;
class QRectF;

namespace lmms::gui
{

//! Knob and fader looks picked in Settings > Knobs and faders.
//! "Theme" keeps what the theme draws (LMMS default behavior).
class ControlStyle
{
public:
	enum class KnobLook { Theme, Flat, Arc, Vintage };
	enum class FaderLook { Theme, Flat, Classic };

	static KnobLook knobLook();
	static FaderLook faderLook();
	static void setKnobLook(KnobLook look);   //!< saved + every knob redrawn
	static void setFaderLook(FaderLook look); //!< saved + every fader redrawn

	//! Colors of the theme knobs (value arc, face, ring), read from the style sheet
	struct Colors
	{
		QColor accent;
		QColor face;
		QColor ring;
	};
	static Colors themeColors(); //!< cached
	//! The style sheet changed (palette switch): read the colors again, redraw
	static void themeChanged();

	static QStringList knobLookNames();
	static QStringList faderLookNames();

	//! Draw a knob of radius `r` around `center`. `startDeg`/`spanDeg` is the
	//! value arc (Qt angles), `pointer` the line to the current value.
	static void drawKnob(QPainter& p, KnobLook look, const QPointF& center, float r,
		int startDeg16, int spanDeg16, int fullSpanDeg16, const QLineF& pointer,
		const QColor& accent, const QColor& face, const QColor& ring);

	//! Draw a fader cap in `rect`
	static void drawFaderCap(QPainter& p, FaderLook look, const QRectF& rect,
		const QColor& accent, const QColor& face);

private:
	static void refreshAll();
};

} // namespace lmms::gui

#endif // LMMS_GUI_CONTROL_STYLE_H
