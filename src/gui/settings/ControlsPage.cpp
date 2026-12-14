/*
 * ControlsPage.cpp - settings page: knob and fader looks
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


#include <cmath>

#include <QButtonGroup>
#include <QGridLayout>
#include <QCheckBox>
#include <QLabel>
#include <QPainter>
#include <QtMath>
#include <QToolButton>
#include <QVBoxLayout>

#include "ControlStyle.h"
#include "StepPainter.h"
#include "embed.h"
#include "FlSettingsDialog.h"

namespace lmms::gui
{

namespace
{

//! Three knobs at 20 %, 55 % and 90 %, drawn with `look`
QPixmap knobPreview(ControlStyle::KnobLook look, const QPalette& pal)
{
	QPixmap pm(150, 56);
	pm.fill(pal.color(QPalette::Window));
	QPainter p(&pm);
	const double values[] = {0.2, 0.55, 0.9};
	for (int i = 0; i < 3; ++i)
	{
		const QPointF c(25 + i * 50, 28);
		const float r = 18;
		const double total = 270;
		const double angle = -total / 2 + values[i] * total; // like Knob: 0 = top
		const int start16 = static_cast<int>((90.0 + total / 2.0) * 16);
		const int span16 = static_cast<int>((-angle - total / 2.0) * 16);
		const double rad = qDegreesToRadians(90.0 - angle);
		const QLineF pointer(c, c + QPointF(std::cos(rad) * r, -std::sin(rad) * r));
		if (look == ControlStyle::KnobLook::Theme)
		{
			// The theme knob: picture of the usual pixmap knob
			const QPixmap knob = embed::getIconPixmap("knob02");
			p.drawPixmap(QPointF(c.x() - knob.width() / 2.0, c.y() - knob.height() / 2.0), knob);
			continue;
		}
		const auto colors = ControlStyle::themeColors();
		ControlStyle::drawKnob(p, look, c, r, start16, span16, static_cast<int>(-total * 16), pointer,
			colors.accent, colors.face, colors.ring);
	}
	return pm;
}

QPixmap faderPreview(ControlStyle::FaderLook look, const QPalette& pal)
{
	QPixmap pm(150, 56);
	pm.fill(pal.color(QPalette::Window));
	QPainter p(&pm);
	for (int i = 0; i < 4; ++i)
	{
		const int x = 25 + i * 34;
		p.fillRect(QRect(x - 2, 6, 4, 44), pal.color(QPalette::Shadow));
		const QRectF cap(x - 9, 10 + i * 8, 18, 10);
		if (look == ControlStyle::FaderLook::Theme)
		{
			const QPixmap knob = embed::getIconPixmap("fader_knob");
			p.drawPixmap(QPointF(x - knob.width() / 2.0, cap.top()), knob);
		}
		else
		{
			const auto colors = ControlStyle::themeColors();
			ControlStyle::drawFaderCap(p, look, cap, colors.accent, colors.face);
		}
	}
	return pm;
}

class ControlsPage : public QWidget
{
public:
	explicit ControlsPage(QWidget* parent) :
		QWidget(parent)
	{
		auto layout = new QVBoxLayout(this);
		layout->setContentsMargins(0, 0, 0, 0);

		auto t1 = new QLabel(tr("Knobs"), this);
		t1->setObjectName("settingsTitle");
		layout->addWidget(t1);
		auto knobs = new QGridLayout;
		auto knobGroup = new QButtonGroup(this);
		const QStringList knobNames = ControlStyle::knobLookNames();
		for (int i = 0; i < knobNames.size(); ++i)
		{
			const auto look = static_cast<ControlStyle::KnobLook>(i);
			auto b = choice(knobNames[i], knobPreview(look, palette()), ControlStyle::knobLook() == look);
			knobGroup->addButton(b);
			knobs->addWidget(b, 0, i);
			connect(b, &QToolButton::clicked, this, [look]() { ControlStyle::setKnobLook(look); });
		}
		layout->addLayout(knobs);

		auto t2 = new QLabel(tr("Faders"), this);
		t2->setObjectName("settingsTitle");
		layout->addWidget(t2);
		auto faders = new QGridLayout;
		auto faderGroup = new QButtonGroup(this);
		const QStringList faderNames = ControlStyle::faderLookNames();
		for (int i = 0; i < faderNames.size(); ++i)
		{
			const auto look = static_cast<ControlStyle::FaderLook>(i);
			auto b = choice(faderNames[i], faderPreview(look, palette()), ControlStyle::faderLook() == look);
			faderGroup->addButton(b);
			faders->addWidget(b, 0, i);
			connect(b, &QToolButton::clicked, this, [look]() { ControlStyle::setFaderLook(look); });
		}
		layout->addLayout(faders);

		auto t3 = new QLabel(tr("Mouse"), this);
		t3->setObjectName("settingsTitle");
		layout->addWidget(t3);
		// FL General settings: "Use both mouse buttons in step sequencer"
		auto bothButtons = new QCheckBox(tr("Step sequencer: left click turns steps on, right click turns "
			"them off, drag to paint (FL). Off: a left click switches a step (LMMS)."), this);
		bothButtons->setChecked(StepPainter::bothButtons());
		connect(bothButtons, &QCheckBox::toggled, this, [](bool on) { StepPainter::setBothButtons(on); });
		layout->addWidget(bothButtons);
		layout->addStretch();
	}

private:
	QToolButton* choice(const QString& name, const QPixmap& preview, bool checked)
	{
		auto b = new QToolButton(this);
		b->setObjectName("layoutChoice");
		b->setCheckable(true);
		b->setChecked(checked);
		b->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
		b->setIconSize(preview.size());
		b->setIcon(QIcon(preview));
		b->setText(name);
		return b;
	}
};

} // namespace


QWidget* createControlsPage(QWidget* parent)
{
	return new ControlsPage(parent);
}

} // namespace lmms::gui
