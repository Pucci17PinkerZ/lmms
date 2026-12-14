/*
 * PatternRenameDialog.cpp - F2: rename the current pattern, F2 again: next color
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


#include "PatternRenameDialog.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QShortcut>
#include <QToolButton>
#include <QVBoxLayout>

#include "Engine.h"
#include "PatternColors.h"
#include "PatternStore.h"
#include "PatternTrack.h"
#include "Song.h"

namespace lmms::gui
{

PatternRenameDialog::PatternRenameDialog(Track* patternTrack, QWidget* parent) :
	QDialog(parent),
	m_track(patternTrack)
{
	setObjectName("patternRenameDialog");
	setWindowTitle(tr("Pattern name and color"));

	auto layout = new QVBoxLayout(this);
	auto row = new QHBoxLayout;
	m_swatch = new QToolButton(this);
	m_swatch->setObjectName("patternColorButton");
	m_swatch->setToolTip(tr("Next color (F2)"));
	m_swatch->setIconSize(QSize(18, 18));
	m_name = new QLineEdit(patternTrack->name(), this);
	m_name->selectAll();
	row->addWidget(m_swatch);
	row->addWidget(m_name, 1);
	layout->addLayout(row);
	auto hint = new QLabel(tr("Enter: OK   F2: next color   Esc: cancel"), this);
	hint->setObjectName("commandPaletteHint");
	layout->addWidget(hint);

	if (patternTrack->color())
	{
		m_color = *patternTrack->color();
		m_hasColor = true;
		for (int i = 0; i < PatternColorCount; ++i)
		{
			if (patternColor(i) == m_color) { m_colorIndex = i; }
		}
	}
	updateSwatch();

	// The pattern disappears (new project, track deleted): nothing left to rename.
	// Queued: closing the window moves the focus, which must not happen in the middle of
	// the project being cleared (other windows would see half-deleted tracks).
	connect(patternTrack, &QObject::destroyed, this, &QDialog::reject, Qt::QueuedConnection);
	connect(m_swatch, &QToolButton::clicked, this, &PatternRenameDialog::nextColor);
	connect(m_name, &QLineEdit::returnPressed, this, &QDialog::accept);
	connect(this, &QDialog::accepted, this, &PatternRenameDialog::apply);
	resize(320, sizeHint().height());
}


void PatternRenameDialog::openForCurrentPattern(QWidget* parent)
{
	Track* t = PatternTrack::findPatternTrack(Engine::patternStore()->currentPattern());
	if (!t) { return; }
	auto dialog = new PatternRenameDialog(t, parent);
	dialog->setAttribute(Qt::WA_DeleteOnClose);
	dialog->show();
	dialog->m_name->setFocus();
}


void PatternRenameDialog::nextColor()
{
	m_colorIndex = (m_colorIndex + 1) % PatternColorCount;
	m_color = patternColor(m_colorIndex);
	m_hasColor = true;
	updateSwatch();
}


void PatternRenameDialog::updateSwatch()
{
	QPixmap pm(18, 18);
	pm.fill(Qt::transparent);
	QPainter p(&pm);
	p.setRenderHint(QPainter::Antialiasing);
	p.setPen(QColor(0, 0, 0, 160));
	p.setBrush(m_hasColor ? m_color : QColor(Qt::transparent));
	p.drawRoundedRect(QRectF(0.5, 0.5, 17, 17), 3, 3);
	m_swatch->setIcon(QIcon(pm));
}


void PatternRenameDialog::apply()
{
	if (!m_track) { return; }
	m_track->addJournalCheckPoint();
	const QString name = m_name->text().trimmed();
	if (!name.isEmpty()) { m_track->setName(name); }
	if (m_hasColor) { m_track->setColor(m_color); }
	Engine::getSong()->setModified();
}

} // namespace lmms::gui
