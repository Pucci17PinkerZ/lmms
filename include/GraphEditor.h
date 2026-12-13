/*
 * GraphEditor.h - FL-style per-step value editor under a pattern editor track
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

#ifndef LMMS_GUI_GRAPH_EDITOR_H
#define LMMS_GUI_GRAPH_EDITOR_H

#include <QPointer>
#include <QWidget>

class QButtonGroup;

namespace lmms
{
class Track;
}

namespace lmms::gui
{

class GraphBars;
class PatternEditor;
class TrackView;

//! FL Channel Rack > Graph Editor: the note, velocity, pan, fine pitch and shift
//! of each step, shown right under the chosen track of the pattern editor.
//! Ctrl+K, the toolbar button and the track's right-click menu open it; it
//! follows the track the user clicks, and the current pattern.
class GraphEditor : public QWidget
{
	Q_OBJECT
public:
	explicit GraphEditor(PatternEditor* editor);

	//! Ctrl+K / toolbar: open under the last clicked track, or close
	void toggle();
	//! Right-click menu: open under `track`; the same track again closes it
	void toggleFor(Track* track);
	void openFor(Track* track);
	void closeEditor();
	bool isOpen() const { return m_open; }

signals:
	void openChanged(bool open);

protected:
	bool eventFilter(QObject* watched, QEvent* event) override;
	void resizeEvent(QResizeEvent* event) override;
	void paintEvent(QPaintEvent* event) override;

private:
	void focusTrack(Track* track); //!< a track was clicked: follow it when open
	void refresh();                //!< clip of the current pattern, then columns
	void syncColumns();            //!< line the bars up with the step buttons
	TrackView* trackView() const;
	Track* defaultTrack() const;

	QPointer<PatternEditor> m_editor;
	QPointer<Track> m_track;     //!< the track the editor is open under
	QPointer<Track> m_focus;     //!< last track clicked in the pattern editor
	QPointer<QWidget> m_watched; //!< content area of that track (its width sets the columns)
	bool m_open = false;
	QWidget* m_tabs;
	QButtonGroup* m_tabGroup;
	GraphBars* m_bars;
};

} // namespace lmms::gui

#endif // LMMS_GUI_GRAPH_EDITOR_H
