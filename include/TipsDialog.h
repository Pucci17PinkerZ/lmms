/*
 * TipsDialog.h - tips cards (like the Apple Tips app)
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


#ifndef LMMS_GUI_TIPS_DIALOG_H
#define LMMS_GUI_TIPS_DIALOG_H

#include <QDialog>
#include <QStringList>

class QLabel;
class QHBoxLayout;
class QPushButton;

namespace lmms::gui
{

class TipCard;

//! One tip per page: a drawing of the keys, a title and two lines of text.
//! Arrows / dots move between tips; chips at the top jump to a topic.
class TipsDialog : public QDialog
{
	Q_OBJECT
public:
	struct Tip
	{
		QString topic;
		QString title;
		QString text;
		QStringList shortcutIds; //!< actions whose keys are drawn
		QStringList keys;        //!< extra keys drawn as is (e.g. "Drag")
	};

	explicit TipsDialog(QWidget* parent);

	static void open(QWidget* parent);
	static QList<Tip> tips();

protected:
	void keyPressEvent(QKeyEvent* event) override;

private:
	void showTip(int index);

	QList<Tip> m_tips;
	int m_index = 0;
	TipCard* m_card;
	QLabel* m_counter;
	QHBoxLayout* m_dots;
	QHBoxLayout* m_topics;
	QPushButton* m_prev;
	QPushButton* m_next;
};

} // namespace lmms::gui

#endif // LMMS_GUI_TIPS_DIALOG_H
