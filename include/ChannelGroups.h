/*
 * ChannelGroups.h - FL channel groups: show only one group in the pattern editor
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


#ifndef LMMS_GUI_CHANNEL_GROUPS_H
#define LMMS_GUI_CHANNEL_GROUPS_H

#include <QObject>
#include <QPointer>
#include <QStringList>

namespace lmms::gui
{

class PatternEditor;

//! FL "Channel filter groups": each track can belong to a group (saved in
//! the project). The pattern editor shows all tracks, or one group only.
//! New instruments go into the shown group. PgUp / PgDn change the group.
class ChannelGroups : public QObject
{
	Q_OBJECT
public:
	static ChannelGroups* inst();

	void setEditor(PatternEditor* editor);

	//! Groups used by the tracks of the pattern editor, sorted
	QStringList groups() const;

	//! "" = all tracks
	QString current() const { return m_current; }
	void setCurrent(const QString& group);
	void next();
	void previous();

	//! Hide / show track views for the current group
	void apply();

signals:
	void changed();

private:
	ChannelGroups() = default;
	QPointer<PatternEditor> m_editor;
	QString m_current;
};

} // namespace lmms::gui

#endif // LMMS_GUI_CHANNEL_GROUPS_H
