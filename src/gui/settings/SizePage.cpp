/*
 * SizePage.cpp - settings page: interface size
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


#include <QCheckBox>
#include <QComboBox>
#include <QFormLayout>
#include <QLabel>
#include <QSlider>
#include <QVBoxLayout>

#include "FlSettingsDialog.h"
#include "UiScale.h"

namespace lmms::gui
{

namespace
{

class SizePage : public QWidget
{
public:
	explicit SizePage(QWidget* parent) :
		QWidget(parent)
	{
		auto layout = new QVBoxLayout(this);
		layout->setContentsMargins(0, 0, 0, 0);
		auto title = new QLabel(tr("Interface size"), this);
		title->setObjectName("settingsTitle");
		layout->addWidget(title);

		// Global scale: everything (needs a restart, Qt reads it at start)
		auto form = new QFormLayout;
		auto scale = new QComboBox(this);
		const double scales[] = {0.75, 0.9, 1.0, 1.1, 1.25, 1.5, 1.75, 2.0};
		const double current = UiScale::globalScale();
		for (double s : scales)
		{
			scale->addItem(QString("%1 %").arg(qRound(s * 100)), s);
			if (std::abs(s - current) < 0.01) { scale->setCurrentIndex(scale->count() - 1); }
		}
		auto restart = new QLabel(tr("Applied at the next start of LMMS."), this);
		restart->setVisible(false);
		connect(scale, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [scale, restart](int) {
			UiScale::setGlobalScale(scale->currentData().toDouble());
			restart->setVisible(true);
		});
		form->addRow(tr("Whole interface"), scale);
		form->addRow(QString(), restart);
		layout->addLayout(form);

		auto zonesTitle = new QLabel(tr("Text size per zone (applied now)"), this);
		zonesTitle->setObjectName("settingsTitle");
		layout->addWidget(zonesTitle);

		auto zones = new QFormLayout;
		addZone(zones, tr("Browser (left tree)"), UiScale::Zone::Browser);
		addZone(zones, tr("Panel tabs"), UiScale::Zone::Tabs);
		addZone(zones, tr("Menus"), UiScale::Zone::Menus);
		layout->addLayout(zones);

		// FL "High visibility" (General settings > Display)
		auto highVis = new QCheckBox(tr("High visibility: thick outlines on hover and focus"), this);
		highVis->setChecked(UiScale::highVisibility());
		connect(highVis, &QCheckBox::toggled, this, [](bool on) { UiScale::setHighVisibility(on); });
		layout->addWidget(highVis);
		layout->addStretch();
	}

private:
	void addZone(QFormLayout* form, const QString& name, UiScale::Zone zone)
	{
		auto row = new QWidget(this);
		auto h = new QHBoxLayout(row);
		h->setContentsMargins(0, 0, 0, 0);
		auto slider = new QSlider(Qt::Horizontal, row);
		slider->setRange(70, 200);
		slider->setSingleStep(5);
		slider->setPageStep(10);
		slider->setValue(UiScale::zonePercent(zone));
		auto value = new QLabel(QString("%1 %").arg(slider->value()), row);
		value->setMinimumWidth(48);
		h->addWidget(slider, 1);
		h->addWidget(value);
		// Apply when the slider is released (or with the keys), not at every pixel
		connect(slider, &QSlider::valueChanged, value, [value](int v) { value->setText(QString("%1 %").arg(v)); });
		connect(slider, &QSlider::sliderReleased, this, [slider, zone]() { UiScale::setZonePercent(zone, slider->value()); });
		connect(slider, &QSlider::actionTriggered, this, [slider, zone](int action) {
			if (action != QAbstractSlider::SliderMove)
			{
				QMetaObject::invokeMethod(slider, [slider, zone]() { UiScale::setZonePercent(zone, slider->value()); },
					Qt::QueuedConnection);
			}
		});
		form->addRow(name, row);
	}
};

} // namespace


QWidget* createSizePage(QWidget* parent)
{
	return new SizePage(parent);
}

} // namespace lmms::gui
