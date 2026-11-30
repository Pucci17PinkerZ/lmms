/*
 * FlLayout.cpp - arrange the editor windows like FL Studio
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

#include "FlLayout.h"

#include <QMdiArea>
#include <QMdiSubWindow>
#include <algorithm>

#include "AutomationEditor.h"
#include "ControllerRackView.h"
#include "GuiApplication.h"
#include "MixerView.h"
#include "PatternEditor.h"
#include "PianoRoll.h"
#include "SongEditor.h"
#include "SubWindow.h"

namespace lmms::gui
{

namespace
{

// Layout sizes (pixels). Tweak here to change the layout.
constexpr int Gap = 2;              // space between windows
constexpr int PlaylistMin = 700;    // below this, the pattern editor floats
constexpr int MixerMin = 240;       // bottom row (mixer) height, at least
constexpr double MixerMaxRatio = 0.55; // ... and at most this part of the height

// The sub-window that holds `w`, or nullptr if `w` is detached or missing.
QMdiSubWindow* subWindowOf(QWidget* w)
{
	if (!w) { return nullptr; }
	auto win = qobject_cast<SubWindow*>(w->parentWidget());
	if (!win || win->isDetached()) { return nullptr; }
	return win;
}

// Place a window at `rect`, optionally showing it.
void place(QWidget* w, const QRect& rect, bool show)
{
	QMdiSubWindow* win = subWindowOf(w);
	if (!win) { return; }
	if (win->isMaximized() || win->isMinimized()) { win->showNormal(); }
	win->setGeometry(rect);
	if (show)
	{
		w->show();
		win->show();
	}
}

} // namespace

FlLayoutRects computeFlLayout(const QSize& area, int patternWidth, int mixerHeight)
{
	const int w = area.width();
	const int h = area.height();

	const int mixerMax = std::max(MixerMin, static_cast<int>(h * MixerMaxRatio));
	const int mixer = std::clamp(mixerHeight, MixerMin, mixerMax);
	const int topHeight = std::max(100, h - mixer - Gap);

	FlLayoutRects r;
	// On a tiny workspace keep the mixer inside it (100 px minimum otherwise).
	const int mixerRoom = h - topHeight - Gap;
	r.mixer = QRect(0, topHeight + Gap, w, mixerRoom > 0 ? mixerRoom : 100);

	if (w - patternWidth - Gap >= PlaylistMin)
	{
		// Room enough: pattern editor in a left column, playlist on the right.
		r.patternEditor = QRect(0, 0, patternWidth, topHeight);
		r.songEditor = QRect(patternWidth + Gap, 0, w - patternWidth - Gap, topHeight);
	}
	else
	{
		// Small screen: playlist uses the full width, pattern editor floats on top.
		r.songEditor = QRect(0, 0, w, topHeight);
		r.patternEditor = QRect(0, 0, std::min(patternWidth, w), std::min(topHeight, 400));
	}
	return r;
}

void applyFlLayout(QMdiArea* workspace)
{
	if (!workspace || !getGUI()) { return; }

	GuiApplication* gui = getGUI();

	// Width the pattern editor needs (its size hint + window frame).
	int patternWidth = 400;
	if (auto win = qobject_cast<SubWindow*>(gui->patternEditor()->parentWidget()))
	{
		patternWidth = gui->patternEditor()->sizeHint().width() + 2 * win->frameWidth();
	}

	// Height the mixer needs (faders fully visible): content + title bar + frame.
	int mixerHeight = MixerMin;
	if (auto win = qobject_cast<SubWindow*>(gui->mixerView()->parentWidget()))
	{
		const int content = std::max(gui->mixerView()->sizeHint().height(),
			gui->mixerView()->minimumSizeHint().height());
		mixerHeight = content + win->titleBarHeight() + win->frameWidth();
	}

	const FlLayoutRects r = computeFlLayout(workspace->viewport()->size(), patternWidth, mixerHeight);

	// Song editor first, so the floating pattern editor (small screens) stays on top.
	place(gui->songEditor(), r.songEditor, true);
	place(gui->patternEditor(), r.patternEditor, true);
	place(gui->mixerView(), r.mixer, true);

	// Editors that open on demand: same spot as the playlist, keep them hidden.
	place(gui->pianoRoll(), r.songEditor, false);
	place(gui->automationEditor(), r.songEditor, false);

	if (QMdiSubWindow* rack = subWindowOf(gui->getControllerRackView()))
	{
		rack->hide();
	}

	// Pattern editor in front (it may float over the playlist on small screens).
	if (QMdiSubWindow* pattern = subWindowOf(gui->patternEditor()))
	{
		workspace->setActiveSubWindow(pattern);
	}
}

} // namespace lmms::gui
