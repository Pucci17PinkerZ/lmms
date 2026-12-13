/*
 * HintBar.cpp - FL Studio style hint bar: name and value of the hovered control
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

#include "HintBar.h"

#include <QApplication>
#include <QEvent>
#include <QLabel>
#include <QToolButton>
#include <QVBoxLayout>

#include "AutomatableModel.h"
#include "AutomatableModelView.h"

namespace lmms::gui
{

namespace
{

// How many parents we climb to find a tooltip (icons inside buttons, etc.).
constexpr int TooltipSearchDepth = 3;

// First non-empty tooltip of w or its close parents, as one line.
QString tooltipOf(QWidget* w)
{
	for (int i = 0; w && i <= TooltipSearchDepth; ++i, w = w->parentWidget())
	{
		QString tip = w->toolTip();
		if (!tip.isEmpty())
		{
			tip.replace('\n', ' ');
			return tip.simplified();
		}
	}
	return {};
}

//! Gestures of a widget that is not a knob/fader (buttons with a menu, editors)
QString gesturesOf(QWidget* w)
{
	for (int i = 0; w && i <= TooltipSearchDepth; ++i, w = w->parentWidget())
	{
		// A widget can list its hidden gestures itself (e.g. a mixer track)
		if (const QVariant own = w->property("hintGestures"); own.isValid()) { return own.toString(); }
		if (auto button = qobject_cast<QToolButton*>(w); button && button->menu())
		{
			return button->popupMode() == QToolButton::InstantPopup
				? HintBar::tr("Click: menu")
				: HintBar::tr("Click: action  -  arrow: menu");
		}
		if (w->contextMenuPolicy() == Qt::CustomContextMenu || w->contextMenuPolicy() == Qt::ActionsContextMenu)
		{
			return HintBar::tr("Right-click: menu");
		}
	}
	return {};
}

} // namespace

HintBar::HintBar(QWidget* parent) :
	QFrame(parent),
	m_title(new QLabel(this)),
	m_value(new QLabel(this)),
	m_gestures(new QLabel(this))
{
	setObjectName("hintBar");
	setFixedSize(300, 58);

	m_title->setObjectName("hintBarTitle");
	m_value->setObjectName("hintBarValue");
	m_gestures->setObjectName("hintBarGestures");
	for (QLabel* label : {m_title, m_value, m_gestures})
	{
		label->setTextFormat(Qt::PlainText);
		label->setAttribute(Qt::WA_TransparentForMouseEvents);
	}

	auto layout = new QVBoxLayout(this);
	layout->setContentsMargins(8, 4, 8, 4);
	layout->setSpacing(2);
	layout->addWidget(m_title);
	layout->addWidget(m_value);
	layout->addWidget(m_gestures);
	layout->addStretch();

	// Watch the whole application for "mouse entered a widget".
	qApp->installEventFilter(this);
	clear();
	s_instance = this;
}

HintBar::~HintBar()
{
	if (s_instance == this) { s_instance = nullptr; }
	if (qApp) { qApp->removeEventFilter(this); }
}

HintBar* HintBar::s_instance = nullptr;

void HintBar::describe(QWidget* source, const QString& title, const QString& value, const QString& gestures)
{
	if (!s_instance) { return; }
	QObject::disconnect(s_instance->m_modelConnection);
	s_instance->m_hovered = source;
	s_instance->m_model = nullptr;
	s_instance->m_title->setText(title);
	s_instance->m_value->setText(value);
	s_instance->m_gestures->setText(gestures);
}

bool HintBar::eventFilter(QObject* watched, QEvent* event)
{
	// Only look, never consume: always let the event continue.
	if (event->type() == QEvent::Enter && watched->isWidgetType())
	{
		auto w = static_cast<QWidget*>(watched);
		if (w != this && !isAncestorOf(w)) { showFor(w); }
	}
	else if (event->type() == QEvent::Leave && watched == m_hovered)
	{
		clear();
	}
	return false;
}

void HintBar::showFor(QWidget* w)
{
	QObject::disconnect(m_modelConnection);
	m_hovered = w;
	m_model = nullptr;

	// Knobs, faders, LCD spin boxes...: name + live value.
	if (auto view = dynamic_cast<AutomatableModelView*>(w))
	{
		if (AutomatableModel* model = view->modelUntyped())
		{
			m_model = model;
			// isAutomated() scans every track and clip: do it once per hover,
			// not on every value change (that would be hundreds of times a
			// second during playback).
			m_automated = model->isAutomated();
			const QString name = model->displayName().isEmpty() ? tooltipOf(w) : model->displayName();
			m_title->setText(name);
			// FL rule: say which hidden gestures this control accepts
			m_gestures->setText(tr("Right-click menu | Alt+click reset | Ctrl+drag link"));
			m_modelConnection = connect(model, &Model::dataChanged, this, &HintBar::showModelValue);
			showModelValue();
			return;
		}
	}

	// Anything else: its tooltip, if it has one. Otherwise keep the last title
	// (no flicker over empty space) but drop the value: it is no longer live.
	const QString tip = tooltipOf(w);
	const QString gestures = gesturesOf(w);
	// Nothing to say about this spot: show the general help, not empty lines
	if (tip.isEmpty() && gestures.isEmpty())
	{
		clear();
		return;
	}
	m_title->setText(tip.isEmpty() ? m_title->text() : tip);
	m_value->clear();
	m_gestures->setText(gestures);
}

void HintBar::showModelValue()
{
	if (!m_model) { return; }
	QString text = m_model->displayValue(m_model->value<float>());
	if (m_automated) { text += "  (" + tr("automated") + ")"; }
	m_value->setText(text);
}

void HintBar::clear()
{
	QObject::disconnect(m_modelConnection);
	m_hovered = nullptr;
	m_model = nullptr;
	m_title->setText(tr("Hint bar"));
	m_value->setText(tr("Hover a control to see its value"));
	m_gestures->setText(tr("Ctrl+Tab: find any command  -  F1: tips"));
}

} // namespace lmms::gui
