/*
 * ClipBrush.h - delete / mute tool dragged over several clips (FL)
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


#ifndef LMMS_GUI_CLIP_BRUSH_H
#define LMMS_GUI_CLIP_BRUSH_H

#include <QObject>
#include <QPointer>
#include <QSet>

namespace lmms::gui
{

class ClipView;

//! FL: with the Delete (D) or Mute (T) tool, click and drag over clips to
//! delete / mute each one the mouse passes over (once per clip).
class ClipBrush : public QObject
{
	Q_OBJECT
public:
	enum class Mode { Erase, Mute };

	//! Start at `first` (may be null: started on an empty spot)
	static void start(Mode mode, ClipView* first);

protected:
	bool eventFilter(QObject* watched, QEvent* event) override;

private:
	explicit ClipBrush(Mode mode);
	void apply(ClipView* clip);

	Mode m_mode;
	QSet<ClipView*> m_done;
};

} // namespace lmms::gui

#endif // LMMS_GUI_CLIP_BRUSH_H
