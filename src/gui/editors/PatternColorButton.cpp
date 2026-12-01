/*
 * PatternColorButton.cpp - color of the current pattern, in the pattern editor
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


#include "PatternColorButton.h"

#include <QMenu>
#include <QPainter>

#include "ColorChooser.h"
#include "ComboBoxModel.h"
#include "Engine.h"
#include "PatternColors.h"
#include "PatternStore.h"
#include "PatternTrack.h"
#include "Song.h"

namespace lmms::gui
{

namespace
{

QIcon swatch(const std::optional<QColor>& color, int size = 14)
{
	QPixmap pm(size, size);
	pm.fill(Qt::transparent);
	QPainter p(&pm);
	p.setRenderHint(QPainter::Antialiasing);
	p.setPen(QColor(0, 0, 0, 160));
	if (color)
	{
		p.setBrush(*color);
		p.drawRoundedRect(QRectF(0.5, 0.5, size - 1, size - 1), 3, 3);
	}
	else
	{
		// No color: empty box with a diagonal line
		p.setBrush(Qt::NoBrush);
		p.setPen(QColor(200, 200, 200));
		p.drawRoundedRect(QRectF(0.5, 0.5, size - 1, size - 1), 3, 3);
		p.drawLine(QPointF(2, size - 2), QPointF(size - 2, 2));
	}
	return QIcon(pm);
}

void applyColor(Track* track, const std::optional<QColor>& color)
{
	track->addJournalCheckPoint();
	track->setColor(color);
	Engine::getSong()->setModified();
}

} // namespace


PatternColorButton::PatternColorButton(PatternStore* ps, ComboBoxModel* patternModel, QWidget* parent) :
	QToolButton(parent),
	m_ps(ps)
{
	setObjectName("patternColorButton");
	setToolTip(tr("Pattern color"));
	setPopupMode(QToolButton::InstantPopup);
	m_menu = new QMenu(this);
	setMenu(m_menu);
	connect(m_menu, &QMenu::aboutToShow, this, [this]() {
		m_menu->clear();
		if (Track* t = currentPatternTrack()) { fillColorMenu(m_menu, t, this); }
	});
	connect(patternModel, &ComboBoxModel::dataChanged, this, &PatternColorButton::refresh);
	refresh();
}


Track* PatternColorButton::currentPatternTrack() const
{
	return PatternTrack::findPatternTrack(m_ps->currentPattern());
}


void PatternColorButton::refresh()
{
	Track* t = currentPatternTrack();
	// Follow color changes of the shown pattern (from any menu)
	if (t != m_watched)
	{
		if (m_watched) { disconnect(m_watched, nullptr, this, nullptr); }
		m_watched = t;
		if (t)
		{
			connect(t, &Track::colorChanged, this, &PatternColorButton::refresh);
			connect(t, &QObject::destroyed, this, [this]() { m_watched = nullptr; refresh(); });
		}
	}
	setEnabled(t != nullptr);
	setIcon(swatch(t ? t->color() : std::nullopt, 16));
}


void PatternColorButton::fillColorMenu(QMenu* menu, Track* track, QWidget* dialogParent)
{
	static const char* names[PatternColorCount] = {
		QT_TRANSLATE_NOOP("PatternColorButton", "Red"), QT_TRANSLATE_NOOP("PatternColorButton", "Orange"),
		QT_TRANSLATE_NOOP("PatternColorButton", "Yellow"), QT_TRANSLATE_NOOP("PatternColorButton", "Lime"),
		QT_TRANSLATE_NOOP("PatternColorButton", "Green"), QT_TRANSLATE_NOOP("PatternColorButton", "Teal"),
		QT_TRANSLATE_NOOP("PatternColorButton", "Blue"), QT_TRANSLATE_NOOP("PatternColorButton", "Indigo"),
		QT_TRANSLATE_NOOP("PatternColorButton", "Violet"), QT_TRANSLATE_NOOP("PatternColorButton", "Magenta"),
		QT_TRANSLATE_NOOP("PatternColorButton", "Pink"), QT_TRANSLATE_NOOP("PatternColorButton", "Tan")};
	for (int i = 0; i < PatternColorCount; ++i)
	{
		const QColor c = patternColor(i);
		QAction* a = menu->addAction(swatch(c), tr(names[i]), menu, [track, c]() { applyColor(track, c); });
		a->setCheckable(true);
		a->setChecked(track->color() && *track->color() == c);
	}
	menu->addSeparator();
	menu->addAction(tr("Other color..."), menu, [track, dialogParent]() {
		const QColor c = ColorChooser{dialogParent}
			.withPalette(ColorChooser::Palette::Track)
			->getColor(track->color().value_or(Qt::white));
		if (c.isValid()) { applyColor(track, c); }
	});
	menu->addAction(swatch(std::nullopt), tr("No color"), menu, [track]() { applyColor(track, std::nullopt); });
}

} // namespace lmms::gui
