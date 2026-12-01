/*
 * ControlStyle.cpp - user choice of knob and fader looks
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


#include "ControlStyle.h"

#include <optional>

#include <QApplication>
#include <QLineF>
#include <QPainter>
#include <QRectF>

#include "ConfigManager.h"
#include "Fader.h"
#include "Knob.h"

namespace lmms::gui
{

namespace
{
// Read once, then kept in memory (paint code asks often)
int s_knobLook = -1;
int s_faderLook = -1;

const char* const KnobIds[] = {"theme", "flat", "arc", "vintage"};
const char* const FaderIds[] = {"theme", "flat", "classic"};

template<std::size_t N>
int readLook(const char* key, const char* const (&ids)[N])
{
	const QString v = ConfigManager::inst()->value("ui", key, "theme");
	for (std::size_t i = 0; i < N; ++i)
	{
		if (v == ids[i]) { return static_cast<int>(i); }
	}
	return 0;
}
} // namespace


ControlStyle::KnobLook ControlStyle::knobLook()
{
	if (s_knobLook < 0) { s_knobLook = readLook("knobstyle", KnobIds); }
	return static_cast<KnobLook>(s_knobLook);
}


ControlStyle::FaderLook ControlStyle::faderLook()
{
	if (s_faderLook < 0) { s_faderLook = readLook("faderstyle", FaderIds); }
	return static_cast<FaderLook>(s_faderLook);
}


void ControlStyle::setKnobLook(KnobLook look)
{
	s_knobLook = static_cast<int>(look);
	ConfigManager::inst()->setValue("ui", "knobstyle", KnobIds[s_knobLook]);
	refreshAll();
}


void ControlStyle::setFaderLook(FaderLook look)
{
	s_faderLook = static_cast<int>(look);
	ConfigManager::inst()->setValue("ui", "faderstyle", FaderIds[s_faderLook]);
	refreshAll();
}


namespace
{
std::optional<ControlStyle::Colors> s_colors;
}


void ControlStyle::themeChanged()
{
	s_colors.reset();
	refreshAll();
}


ControlStyle::Colors ControlStyle::themeColors()
{
	if (s_colors) { return *s_colors; }
	// A hidden knob gets the style sheet rules like any other knob
	Knob probe(KnobType::Styled);
	probe.ensurePolished();
	const QPalette pal = QApplication::palette();
	auto read = [&probe](const char* name, const QColor& fallback) {
		const QColor c = probe.property(name).value<QColor>();
		return c.isValid() ? c : fallback;
	};
	s_colors = Colors{read("valueArcColor", pal.color(QPalette::WindowText)),
		read("faceColor", pal.color(QPalette::Window).darker(140)),
		read("ringColor", pal.color(QPalette::Mid))};
	return *s_colors;
}


QStringList ControlStyle::knobLookNames()
{
	return {QObject::tr("Theme"), QObject::tr("Flat"), QObject::tr("Thin arc"), QObject::tr("Vintage")};
}


QStringList ControlStyle::faderLookNames()
{
	return {QObject::tr("Theme"), QObject::tr("Flat"), QObject::tr("Classic console")};
}


void ControlStyle::refreshAll()
{
	for (QWidget* w : QApplication::allWidgets())
	{
		if (auto knob = qobject_cast<Knob*>(w)) { knob->resetCache(); }
		else if (qobject_cast<Fader*>(w)) { w->update(); }
	}
}


void ControlStyle::drawKnob(QPainter& p, KnobLook look, const QPointF& center, float r,
	int startDeg16, int spanDeg16, int fullSpanDeg16, const QLineF& pointer,
	const QColor& accent, const QColor& face, const QColor& ring)
{
	p.save();
	p.setRenderHint(QPainter::Antialiasing);
	const QRectF box(center.x() - r, center.y() - r, 2 * r, 2 * r);

	switch (look)
	{
		case KnobLook::Flat:
		{
			// Flat disc, full track arc, value arc, short pointer
			p.setPen(Qt::NoPen);
			p.setBrush(face);
			p.drawEllipse(box.adjusted(2, 2, -2, -2));
			const QRectF arcBox = box.adjusted(1, 1, -1, -1);
			p.setPen(QPen(ring, 2, Qt::SolidLine, Qt::FlatCap));
			p.drawArc(arcBox, startDeg16, fullSpanDeg16);
			p.setPen(QPen(accent, 2, Qt::SolidLine, Qt::FlatCap));
			p.drawArc(arcBox, startDeg16, spanDeg16);
			p.setPen(QPen(accent.lighter(130), 2, Qt::SolidLine, Qt::RoundCap));
			p.drawLine(QLineF(center, pointer.p2()).pointAt(0.35), pointer.p2());
			break;
		}
		case KnobLook::Arc:
		{
			// Only arcs and a dot: very light, good for dense racks
			const QRectF arcBox = box.adjusted(1.5, 1.5, -1.5, -1.5);
			p.setPen(QPen(ring, 1.5, Qt::SolidLine, Qt::RoundCap));
			p.drawArc(arcBox, startDeg16, fullSpanDeg16);
			p.setPen(QPen(accent, 3, Qt::SolidLine, Qt::RoundCap));
			p.drawArc(arcBox, startDeg16, spanDeg16);
			p.setPen(Qt::NoPen);
			p.setBrush(accent);
			p.drawEllipse(QLineF(center, pointer.p2()).pointAt(0.55), 1.8, 1.8);
			break;
		}
		case KnobLook::Vintage:
		{
			// Metal cap with a soft shadow and a notch
			QRadialGradient g(center - QPointF(r * 0.3, r * 0.3), r * 1.4);
			g.setColorAt(0, QColor(235, 235, 230));
			g.setColorAt(0.6, QColor(150, 150, 145));
			g.setColorAt(1, QColor(70, 70, 68));
			p.setPen(QPen(QColor(0, 0, 0, 160), 1));
			p.setBrush(g);
			p.drawEllipse(box.adjusted(1, 1, -1, -1));
			p.setPen(QPen(QColor(30, 30, 30), 2, Qt::SolidLine, Qt::RoundCap));
			p.drawLine(QLineF(center, pointer.p2()).pointAt(0.3), QLineF(center, pointer.p2()).pointAt(0.9));
			p.setPen(QPen(accent, 1.5, Qt::SolidLine, Qt::FlatCap));
			p.drawArc(box, startDeg16, spanDeg16);
			break;
		}
		case KnobLook::Theme:
			break;
	}
	p.restore();
}


void ControlStyle::drawFaderCap(QPainter& p, FaderLook look, const QRectF& rect, const QColor& accent, const QColor& face)
{
	p.save();
	p.setRenderHint(QPainter::Antialiasing);
	switch (look)
	{
		case FaderLook::Flat:
		{
			p.setPen(Qt::NoPen);
			p.setBrush(face);
			p.drawRoundedRect(rect, 2, 2);
			p.setBrush(accent);
			const qreal mid = rect.center().y();
			p.drawRect(QRectF(rect.left() + 2, mid - 1, rect.width() - 4, 2));
			break;
		}
		case FaderLook::Classic:
		{
			QLinearGradient g(rect.topLeft(), rect.bottomLeft());
			g.setColorAt(0, QColor(220, 220, 215));
			g.setColorAt(0.5, QColor(160, 160, 155));
			g.setColorAt(1, QColor(90, 90, 88));
			p.setPen(QPen(QColor(20, 20, 20), 1));
			p.setBrush(g);
			p.drawRoundedRect(rect.adjusted(0.5, 0.5, -0.5, -0.5), 1.5, 1.5);
			// Grip lines + center mark
			p.setPen(QPen(QColor(60, 60, 60), 1));
			for (int i = -1; i <= 1; i += 2)
			{
				const qreal y = rect.center().y() + i * rect.height() / 4;
				p.drawLine(QPointF(rect.left() + 3, y), QPointF(rect.right() - 3, y));
			}
			p.setPen(QPen(accent, 1.5));
			p.drawLine(QPointF(rect.left() + 1, rect.center().y()), QPointF(rect.right() - 1, rect.center().y()));
			break;
		}
		case FaderLook::Theme:
			break;
	}
	p.restore();
}

} // namespace lmms::gui
