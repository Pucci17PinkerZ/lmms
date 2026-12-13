/*
 * HintBar.h - FL Studio style hint bar: name and value of the hovered control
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

#ifndef LMMS_GUI_HINT_BAR_H
#define LMMS_GUI_HINT_BAR_H

#include <QFrame>
#include <QPointer>

class QLabel;

namespace lmms
{
class AutomatableModel;
}

namespace lmms::gui
{

//! A small panel in the main toolbar. When the mouse is over a control it shows
//! what the control is and, for knobs/sliders, its live value. It works even
//! when tooltips are disabled. Style it with lmms--gui--HintBar in the theme.
class HintBar : public QFrame
{
	Q_OBJECT
public:
	explicit HintBar(QWidget* parent = nullptr);
	~HintBar() override;

	//! For widgets that paint their own items (graph editor bars...): describe the
	//! spot under the mouse. Shown until the mouse leaves `source`.
	static void describe(QWidget* source, const QString& title, const QString& value, const QString& gestures);

protected:
	bool eventFilter(QObject* watched, QEvent* event) override;

private:
	void showFor(QWidget* w);
	void showModelValue();
	void clear();

	QLabel* m_title;
	QLabel* m_value;
	QLabel* m_gestures; //!< hidden gestures of the hovered control (FL rule R1)
	QPointer<QWidget> m_hovered;              //!< widget currently described
	QPointer<AutomatableModel> m_model;       //!< its model, if it has one
	QMetaObject::Connection m_modelConnection;
	bool m_automated = false;                 //!< cached: computing it walks the whole song

	static HintBar* s_instance;               //!< the one in the main toolbar
};

} // namespace lmms::gui

#endif // LMMS_GUI_HINT_BAR_H
