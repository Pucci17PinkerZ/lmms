/*
 * DockLayout.h - dockable panels (VS Code like) for the main window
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

#ifndef LMMS_GUI_DOCK_LAYOUT_H
#define LMMS_GUI_DOCK_LAYOUT_H

#include <functional>

#include <QElapsedTimer>
#include <QMap>
#include <QObject>
#include <QPixmap>
#include <QStringList>

#include "lmms_export.h"

class QWidget;

namespace ads
{
class CDockManager;
class CDockWidget;
class CDockAreaWidget;
}

namespace lmms::gui
{

//! Owns the dock manager. Panels (browser, pattern editor, piano roll,
//! automation editor, mixer) are dock widgets around a central area that
//! holds the classic workspace (song editor + plugin windows).
class LMMS_EXPORT DockLayout : public QObject
{
	Q_OBJECT
public:
	// Panel ids (also used as object names, saved in the layout state)
	static constexpr const char* Browser = "browser";
	static constexpr const char* PatternEditor = "patternEditor";
	static constexpr const char* PianoRoll = "pianoRoll";
	static constexpr const char* Automation = "automationEditor";
	static constexpr const char* Mixer = "mixer";

	explicit DockLayout(QWidget* parent);
	~DockLayout() override;

	//! Docking is on unless ui/docking is "0" in the config
	static bool enabled();

	//! The dock layout of the main window, or nullptr (docking off / no GUI)
	static DockLayout* instance();

	//! The widget to put in the main window layout
	QWidget* widget() const;

	//! Put `w` (the classic workspace) in the center. Call once, first.
	void setCentral(QWidget* w);

	//! Wrap `w` into a dock panel. It is placed by the next applyPreset().
	ads::CDockWidget* addPanel(QWidget* w, const QString& id, const QString& title, const QPixmap& icon);

	ads::CDockWidget* panel(const QString& id) const;

	//! The dock panel holding `w`, or nullptr if `w` is not docked
	static ads::CDockWidget* dockOf(const QWidget* w);

	//! Open `w`'s panel (if closed), make it the current tab, focus it
	static void showPanel(QWidget* w);
	static void hidePanel(QWidget* w);
	//! Open and current tab (visible to the user)
	static bool isPanelShown(const QWidget* w);

	// Presets (workspace layouts)
	static QStringList presetIds();
	static QString presetName(const QString& id);
	static QString presetDescription(const QString& id);
	//! Small drawing of a preset (boxes with names), for choosers
	static QPixmap presetThumbnail(const QString& id, const QSize& size);
	QString currentPreset() const { return m_currentPreset; }
	void applyPreset(const QString& id);
	void nextPreset();
	//! Save the current layout as the "custom" preset (My layout)
	void saveCustom();

	//! Move the focused panel to a side of the central area (Ctrl+Alt+arrows)
	void moveFocusedPanel(int arrowKey);

	//! Save / restore the user layout (config ui/dockstate)
	void saveState() const;
	bool restoreState();

signals:
	void presetChanged(const QString& id);

protected:
	bool eventFilter(QObject* watched, QEvent* event) override;

private:
	ads::CDockWidget* focusedPanel() const;
	void setSizes(ads::CDockAreaWidget* area, int percentOfParent, int minPx = 0);

	ads::CDockManager* m_manager = nullptr;
	ads::CDockWidget* m_central = nullptr;
	QMap<QString, ads::CDockWidget*> m_panels;
	QString m_currentPreset;
	std::function<void()> m_sizing; //!< sizes of the last preset
	QElapsedTimer m_sizingClock;
};

} // namespace lmms::gui

#endif // LMMS_GUI_DOCK_LAYOUT_H
