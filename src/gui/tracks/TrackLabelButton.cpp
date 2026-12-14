/*
 * TrackLabelButton.cpp - implementation of class trackLabelButton, a label
 *                          which is renamable by double-clicking it
 *
 * Copyright (c) 2004-2008 Tobias Doerffel <tobydox/at/users.sourceforge.net>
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


#include "TrackLabelButton.h"
#include "ChannelCommands.h"
#include "ChannelMenu.h"
#include "PatternEditor.h"
#include "TrackSelection.h"

#include <QMouseEvent>
#include <QWheelEvent>

#include "ConfigManager.h"
#include "DeprecationHelper.h"
#include "embed.h"
#include "Instrument.h"
#include "InstrumentTrack.h"
#include "MidiEvent.h"
#include "RenameDialog.h"
#include "TrackRenameLineEdit.h"
#include "TrackView.h"
#include "Track.h"

namespace lmms::gui
{

TrackLabelButton::TrackLabelButton( TrackView * _tv, QWidget * _parent ) :
	QToolButton( _parent ),
	m_trackView( _tv ),
	m_iconName()
{
	setAcceptDrops( true );
	setFocusPolicy(Qt::NoFocus);
	setCursor(Qt::PointingHandCursor);
	setToolButtonStyle( Qt::ToolButtonTextBesideIcon );

	m_renameLineEdit = new TrackRenameLineEdit( this );
	m_renameLineEdit->hide();
	
	if (isInCompactMode())
	{
		setFixedSize( 32, 29 );
	}
	else
	{
		setFixedSize( 160, 29 );
		connect( m_renameLineEdit, SIGNAL(editingFinished()), this, SLOT(renameFinished()));
	}
	
	setIconSize( QSize( 24, 24 ) );
	connect( m_trackView->getTrack(), SIGNAL(dataChanged()), this, SLOT(update()));
	connect( m_trackView->getTrack(), SIGNAL(nameChanged()), this, SLOT(nameChanged()));
}






void TrackLabelButton::rename()
{
	if (isInCompactMode())
	{
		QString txt = m_trackView->getTrack()->name();
		RenameDialog renameDlg( txt );
		renameDlg.exec();
		if( txt != text() )
		{
			m_trackView->getTrack()->setName( txt );
		}
	}
	else
	{
		const auto & trackName = m_trackView->getTrack()->name();
		m_renameLineEdit->setText(trackName);
		m_renameLineEdit->selectAll();
		m_renameLineEdit->setFocus();

		// Make sure that the rename line edit uses the same font as the widget
		// which is set via style sheets
		m_renameLineEdit->setFont(font());

		// Move the line edit to the correct position by taking the size of the
		// icon into account.
		const auto iconWidth = iconSize().width();
		m_renameLineEdit->move(iconWidth + 1, (height() / 2  - m_renameLineEdit->sizeHint().height() / 2) + 1);
		m_renameLineEdit->setFixedWidth(width() - (iconWidth + 6));

		m_renameLineEdit->show();
	}
}




void TrackLabelButton::renameFinished()
{
	if (!isInCompactMode())
	{
		m_renameLineEdit->clearFocus();
		m_renameLineEdit->hide();
		if( m_renameLineEdit->text() != "" )
		{
			if( m_renameLineEdit->text() != m_trackView->getTrack()->name() )
			{
				setText( elideName( m_renameLineEdit->text() ) );
				m_trackView->getTrack()->setName( m_renameLineEdit->text() );
			}
		}
	}
}




void TrackLabelButton::nameChanged()
{
	setText( elideName( m_trackView->getTrack()->name() ) );
}




void TrackLabelButton::dragEnterEvent( QDragEnterEvent * _dee )
{
	m_trackView->dragEnterEvent( _dee );
}




void TrackLabelButton::dropEvent( QDropEvent * _de )
{
	m_trackView->dropEvent( _de );
	setChecked( true );
}





void TrackLabelButton::mousePressEvent( QMouseEvent * _me )
{
	// Pattern editor = FL channel rack, channel button gestures
	auto editor = dynamic_cast<PatternEditor*>(m_trackView->trackContainerView());
	Track* track = m_trackView->getTrack();
	m_selectClick = false;
	if (editor && _me->button() == Qt::LeftButton)
	{
		if (_me->modifiers() & Qt::ControlModifier)
		{
			// FL: Ctrl+click previews the channel without opening it
			if (auto it = dynamic_cast<InstrumentTrack*>(track))
			{
				it->processInEvent(MidiEvent(MidiNoteOn, 0, DefaultKey, MidiDefaultVelocity));
				m_previewing = true;
			}
			m_selectClick = true;
			_me->accept();
			return;
		}
		if (_me->modifiers() & Qt::ShiftModifier)
		{
			TrackSelection::inst()->selectRange(track, editor);
			editor->focusTrack(track);
			m_selectClick = true;
			_me->accept();
			return;
		}
		// FL: the clicked channel is selected alone; the graph editor follows it
		TrackSelection::inst()->selectOnly(track);
		editor->focusTrack(track);
	}

	if( _me->button() == Qt::RightButton )
	{
		// Pattern editor: the FL channel menu (piano roll, graph editor, rename, fill)
		if (editor && m_trackView->getTrack()->type() == Track::Type::Instrument)
		{
			ChannelMenu::exec(m_trackView, this, mapToGlobal(_me->pos()));
			_me->accept();
			return;
		}
		rename();
	}
	else
	{
		m_buttonRect = QRect( this->mapToGlobal( pos() ), size() );
		_me->ignore();
	}
}




void TrackLabelButton::mouseDoubleClickEvent( QMouseEvent * _me )
{
	rename();
}




void TrackLabelButton::mouseReleaseEvent( QMouseEvent *_me )
{
	if (m_previewing)
	{
		if (auto it = dynamic_cast<InstrumentTrack*>(m_trackView->getTrack()))
		{
			it->processInEvent(MidiEvent(MidiNoteOff, 0, DefaultKey, 0));
		}
		m_previewing = false;
	}
	if (m_selectClick)
	{
		// The press only changed the selection: do not open the instrument
		m_selectClick = false;
		_me->accept();
		return;
	}
	const auto globalPos = globalPosition(_me);
	if (m_buttonRect.contains(globalPos, true) && m_renameLineEdit->isHidden())
	{
		QToolButton::mousePressEvent( _me );
	}
	QToolButton::mouseReleaseEvent( _me );
	_me->ignore();
}


void TrackLabelButton::wheelEvent(QWheelEvent* we)
{
	// FL: Shift+wheel over a channel button moves the selected channels
	const int delta = we->angleDelta().y() != 0 ? we->angleDelta().y() : we->angleDelta().x();
	if (dynamic_cast<PatternEditor*>(m_trackView->trackContainerView()) && we->modifiers() == Qt::ShiftModifier
		&& delta != 0)
	{
		ChannelCommands::move(ChannelCommands::targets(), delta > 0);
		we->accept();
		return;
	}
	QToolButton::wheelEvent(we);
}


void TrackLabelButton::paintEvent(QPaintEvent* pe)
{
	if (m_trackView->getTrack()->type() == Track::Type::Instrument)
	{
		auto it = dynamic_cast<InstrumentTrack*>(m_trackView->getTrack());
		const PixmapLoader* pl;
		auto get_logo = [](InstrumentTrack* it) -> const PixmapLoader*
		{
			return it->instrument()->key().isValid()
				? it->instrument()->key().logo()
				: it->instrument()->descriptor()->logo;
		};
		if (it && it->instrument() &&
			it->instrument()->descriptor() &&
			(pl = get_logo(it)))
		{
			if (pl->pixmapName() != m_iconName)
			{
				m_iconName = pl->pixmapName();
				setIcon(pl->pixmap());
			}
		}
	}
	QToolButton::paintEvent(pe);
}


void TrackLabelButton::resizeEvent(QResizeEvent *_re)
{
	setText( elideName( m_trackView->getTrack()->displayName() ) );
}




QString TrackLabelButton::elideName( const QString &name )
{
	const int spacing = 16;
	const int maxTextWidth = width() - spacing - iconSize().width();
	if( maxTextWidth < 1 )
	{
		setToolTip( m_trackView->getTrack()->displayName() );
		return QString( " " );
	}
	setToolTip( "" );
	QFontMetrics metrics( font() );
	QString elidedName = metrics.elidedText( name, Qt::ElideRight, maxTextWidth );
	return elidedName;
}

bool TrackLabelButton::isInCompactMode() const
{
	return ConfigManager::inst()->value("ui", "compacttrackbuttons").toInt();
}

} // namespace lmms::gui
