/*
 * TipsDialog.cpp - tips cards (like the Apple Tips app)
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


#include "TipsDialog.h"

#include <QCheckBox>
#include <QKeyEvent>
#include <QLabel>
#include <QPainter>
#include <QPainterPath>
#include <QPointer>
#include <QPushButton>
#include <QToolButton>
#include <QVBoxLayout>

#include "ConfigManager.h"
#include "ControlStyle.h"
#include "ShortcutManager.h"

namespace lmms::gui
{

//! The big card: key caps drawn on top, then title and text
class TipCard : public QWidget
{
public:
	explicit TipCard(QWidget* parent) :
		QWidget(parent)
	{
		setObjectName("tipCard");
		setMinimumSize(520, 300);
	}

	void setTip(const TipsDialog::Tip& tip)
	{
		m_tip = tip;
		m_caps.clear();
		// One group of key caps per action, "or" between groups
		for (const QString& id : tip.shortcutIds)
		{
			const QString keys = ShortcutManager::inst()->keysText(id);
			if (!keys.isEmpty()) { m_caps << keys; }
		}
		m_caps << tip.keys;
		update();
	}

protected:
	void paintEvent(QPaintEvent*) override
	{
		QPainter p(this);
		p.setRenderHint(QPainter::Antialiasing);
		const QPalette pal = palette();
		const QColor bg = pal.color(QPalette::Base);
		const QColor accent = ControlStyle::themeColors().accent; // theme accent (FL green)
		const QColor text = pal.color(QPalette::Text);
		const QColor dim = pal.color(QPalette::Disabled, QPalette::Text);

		// Card
		QRectF card = rect().adjusted(1, 1, -1, -1);
		p.setPen(QPen(pal.color(QPalette::Mid), 1));
		p.setBrush(bg);
		p.drawRoundedRect(card, 10, 10);

		// Illustration band
		QRectF band(card.left(), card.top(), card.width(), card.height() * 0.48);
		QPainterPath clip;
		clip.addRoundedRect(card, 10, 10);
		p.save();
		p.setClipPath(clip);
		QLinearGradient g(band.topLeft(), band.bottomRight());
		g.setColorAt(0, accent.darker(170));
		g.setColorAt(1, accent.darker(260));
		p.fillRect(band, g);
		p.restore();

		drawCaps(p, band);

		// Topic, title, text
		QRectF textArea = card.adjusted(24, band.height() + 14, -24, -14);
		QFont f = font();
		f.setPixelSize(11);
		f.setBold(true);
		p.setFont(f);
		p.setPen(accent.lighter(130));
		p.drawText(textArea, Qt::AlignLeft | Qt::AlignTop, m_tip.topic.toUpper());

		f.setPixelSize(18);
		p.setFont(f);
		p.setPen(text);
		QRectF titleRect = textArea.adjusted(0, 18, 0, 0);
		p.drawText(titleRect, Qt::AlignLeft | Qt::AlignTop | Qt::TextWordWrap, m_tip.title);

		f.setPixelSize(12);
		f.setBold(false);
		p.setFont(f);
		p.setPen(dim.lighter(140));
		p.drawText(textArea.adjusted(0, 48, 0, 0), Qt::AlignLeft | Qt::AlignTop | Qt::TextWordWrap, m_tip.text);
	}

private:
	//! Key caps like "Ctrl" "Tab", groups separated by "or"
	void drawCaps(QPainter& p, const QRectF& band)
	{
		if (m_caps.isEmpty()) { return; }
		QFont f = font();
		f.setPixelSize(16);
		f.setBold(true);
		p.setFont(f);
		const QFontMetricsF fm(f);
		const double capH = 46;
		const double gap = 8;

		struct Item { QString text; bool isCap; double w; };
		QList<Item> items;
		for (int g = 0; g < m_caps.size(); ++g)
		{
			if (g > 0) { items.append({tr("or"), false, fm.horizontalAdvance(tr("or")) + 8}); }
			// "Ctrl+Alt+L" -> Ctrl, Alt, L ; keep "+" itself as a key when alone
			QStringList parts = m_caps[g].split('+', Qt::SkipEmptyParts);
			if (m_caps[g].endsWith("++")) { parts << "+"; }
			for (int i = 0; i < parts.size(); ++i)
			{
				if (i > 0) { items.append({"+", false, fm.horizontalAdvance("+") + 4}); }
				items.append({parts[i], true, std::max(capH, fm.horizontalAdvance(parts[i]) + 28)});
			}
		}
		double total = 0;
		for (const Item& it : items) { total += it.w + gap; }
		total -= gap;
		double scale = std::min(1.0, (band.width() - 40) / total);
		p.save();
		p.translate(band.center());
		p.scale(scale, scale);
		double x = -total / 2;
		for (const Item& it : items)
		{
			QRectF r(x, -capH / 2, it.w, capH);
			if (it.isCap)
			{
				// Key cap: shadow, face, top shine
				p.setPen(Qt::NoPen);
				p.setBrush(QColor(0, 0, 0, 90));
				p.drawRoundedRect(r.translated(0, 3), 8, 8);
				p.setBrush(QColor(245, 245, 245));
				p.drawRoundedRect(r, 8, 8);
				p.setBrush(QColor(255, 255, 255));
				p.drawRoundedRect(r.adjusted(3, 3, -3, -8), 6, 6);
				p.setPen(QColor(40, 40, 40));
			}
			else
			{
				p.setPen(QColor(255, 255, 255, 200));
			}
			p.drawText(r, Qt::AlignCenter, it.text);
			x += it.w + gap;
		}
		p.restore();
	}

	TipsDialog::Tip m_tip;
	QStringList m_caps;
};


namespace
{
QPointer<TipsDialog> s_tips;
}


QList<TipsDialog::Tip> TipsDialog::tips()
{
	const QString start = tr("Start");
	const QString windows = tr("Windows");
	const QString edit = tr("Editing");
	const QString look = tr("Look");
	return {
		{start, tr("Find any command"),
			tr("Open the command palette, type a few letters (\"mix\", \"save\", \"layout\") and press Enter. "
			   "Every action of LMMS FL is in there, with its keys."),
			{"app.commandPalette"}, {}},
		{start, tr("Show or hide the browser"),
			tr("The left tree (instruments, samples, presets...) is a panel too: close it to get room, "
			   "bring it back with this key."),
			{"window.browser"}, {}},
		{start, tr("Jump between the main panels"),
			tr("1 Pattern Editor, 2 Piano Roll, 3 Mixer, 4 Song Editor. Press again to hide the panel. "
			   "The same numbers are at the top right of the window."),
			{"panel.1", "panel.2", "panel.3", "panel.4"}, {}},
		{start, tr("FL Studio keys work too"),
			tr("F5 playlist, F6 pattern editor (channel rack), F7 piano roll, F9 mixer."),
			{"fl.playlist", "fl.pattern", "fl.pianoRoll", "fl.mixer"}, {}},
		{windows, tr("Move panels like in VS Code"),
			tr("Drag a panel by its tab: highlighted zones show where it will land. Drop it outside the window to make "
			   "it float. With the keyboard, Ctrl+Alt+arrows sends the focused panel to a side."),
			{"layout.moveLeft", "layout.moveRight"}, {tr("Drag")}},
		{windows, tr("Switch the whole layout"),
			tr("HJKL, FL classic, Compose and Mix are ready-made layouts. Ctrl+Alt+L goes to the next one, "
			   "Settings > Layout shows them all. Ctrl+Shift+H puts the current one back in order."),
			{"layout.next", "layout.reset"}, {}},
		{windows, tr("Full screen"),
			tr("Hide the system bars and give all the space to the music."),
			{"view.fullscreen"}, {}},
		{edit, tr("Add or remove instruments"),
			tr("In the Pattern Editor, the + button under the tracks adds an instrument (like the FL channel "
			   "rack), - removes one. F8 adds one from anywhere."),
			{}, {"+", "-"}},
		{edit, tr("Color your patterns"),
			tr("New patterns get their own color. Right click a pattern track > Color to change it: "
			   "its clips in the playlist follow, and an instrument's color goes to its mixer channel."),
			{}, {tr("Right click")}},
		{edit, tr("Letters are tools (like FL)"),
			tr("Press Ctrl+T to switch the typing keyboard: lit = it plays notes; off = letters are tools in "
			   "the piano roll and the playlist: P draw, B paint, D delete, T mute, C cut, E select, Z zoom, Y play."),
			{"keyboard.typingPiano"}, {"P", "B", "D", "C"}},
		{edit, tr("Paint, delete, mute"),
			tr("Paint (B) repeats clips or notes while you drag. Delete (D) and Mute (T): click a clip, or drag "
			   "over several. Middle + right click together opens the tools under the mouse."),
			{}, {"B", "D", "T"}},
		{edit, tr("Patterns, the FL way"),
			tr("F4: new empty pattern (with its name). F2: rename the pattern, press F2 again to try the next "
			   "color. Alt+C: clone the pattern."),
			{"pattern.new", "pattern.rename", "pattern.clone"}, {}},
		{edit, tr("Select channels, act on all of them"),
			tr("The small light right before the steps selects a channel: click = this one, right-click = add, "
			   "right-drag = several, double-click = all. Ctrl+click a channel name to hear it. The menu at the top "
			   "left of the pattern editor clones, sorts, transposes, routes to free mixer tracks (Ctrl+L)."),
			{}, {tr("Right click"), "Ctrl+L"}},
		{edit, tr("Steps, the FL way"),
			tr("Left click turns a step on, right click turns it off, drag to do several. Ctrl+C / Ctrl+V copy the "
			   "steps of a channel to another, Shift+Ctrl+Left / Right rotate them. Right-click a channel name > "
			   "Advanced fill for Euclidean rhythms."),
			{}, {tr("Right click"), "Ctrl+V"}},
		{edit, tr("Channel groups"),
			tr("Selection > Group selected: put tracks in a group (Drums, Leads...). The Group list, or PgUp / "
			   "PgDn, shows one group only. New instruments go into the group on screen."),
			{}, {"PgUp", "PgDn"}},
		{edit, tr("Graph editor: a value for each step"),
			tr("Ctrl+K, or right-click a track name > Graph editor, opens it under the track: Note, Velocity, "
			   "Pan, Fine pitch, Shift. Drag to set, Ctrl+drag: all bars follow, right-drag: a ramp, "
			   "Alt+click: back to default. Click another track name: it follows."),
			{"pattern.graphEditor"}, {tr("Right drag"), "Alt+Click"}},
		{windows, tr("Mixer views, Compact to Extra large"),
			tr("The Mixer menu (the menu icon in the mixer title bar) > Layout: wider tracks, names under the faders (Alt views), "
			   "the effects of each track listed under it. Alt+Left / Alt+Right or Shift+wheel on a track moves it."),
			{}, {"Alt+Right", tr("Shift+Wheel")}},
		{edit, tr("Knobs: the same gestures everywhere"),
			tr("Drag to change, hold Ctrl (or Shift) for fine changes, Alt+click or middle click for the "
			   "default value, right-click for the menu. The hint bar lists them."),
			{}, {"Alt+Click", "Ctrl+Drag"}},
		{edit, tr("Undo anything"),
			tr("Every edit can be undone, in every editor."),
			{"edit.undo", "edit.redo"}, {}},
		{windows, tr("Plugins: add, close"),
			tr("F8 opens the instrument list under the mouse: pick one, it goes into the pattern editor. "
			   "Alt+F12 closes the plugin windows, F12 closes all windows. Ctrl+F searches in the browser."),
			{"window.pluginPicker", "window.closeAll", "browser.search"}, {}},
		{windows, tr("Your own layout"),
			tr("Settings > Layout > Save the current layout: it becomes \"My layout\", next to HJKL, FL classic, "
			   "Compose and Mix (Ctrl+Alt+L goes through them)."),
			{"layout.next"}, {}},
		{look, tr("Tune the colors"),
			tr("Settings > Theme: a palette, then hue, saturation, brightness and contrast on top. A and B keep "
			   "two versions to compare. High visibility (Interface size) draws thick outlines."),
			{"settings.theme"}, {}},
		{look, tr("Make it yours"),
			tr("Settings: color palette, interface size, knob and fader styles, and every keyboard shortcut."),
			{"settings.open"}, {}},
		{look, tr("Read a value without clicking"),
			tr("Hover a knob or a fader: its name and value show in the hint bar at the top."),
			{}, {tr("Hover")}},
	};
}


TipsDialog::TipsDialog(QWidget* parent) :
	QDialog(parent)
{
	setObjectName("tipsDialog");
	setWindowTitle(tr("Tips"));
	setAttribute(Qt::WA_DeleteOnClose);
	m_tips = tips();

	auto layout = new QVBoxLayout(this);
	layout->setContentsMargins(16, 16, 16, 12);
	layout->setSpacing(10);

	// Topic chips
	m_topics = new QHBoxLayout;
	m_topics->setSpacing(6);
	QStringList seen;
	for (int i = 0; i < m_tips.size(); ++i)
	{
		const QString topic = m_tips[i].topic;
		if (seen.contains(topic)) { continue; }
		seen << topic;
		auto chip = new QToolButton(this);
		chip->setObjectName("tipTopic");
		chip->setText(topic);
		chip->setCheckable(true);
		chip->setAutoRaise(true);
		connect(chip, &QToolButton::clicked, this, [this, i]() { showTip(i); });
		m_topics->addWidget(chip);
	}
	m_topics->addStretch();
	layout->addLayout(m_topics);

	m_card = new TipCard(this);
	layout->addWidget(m_card, 1);

	// Prev / dots / next
	auto nav = new QHBoxLayout;
	m_prev = new QPushButton(tr("Previous"), this);
	m_next = new QPushButton(tr("Next"), this);
	m_counter = new QLabel(this);
	m_dots = new QHBoxLayout;
	m_dots->setSpacing(4);
	for (int i = 0; i < m_tips.size(); ++i)
	{
		auto dot = new QToolButton(this);
		dot->setObjectName("tipDot");
		dot->setCheckable(true);
		dot->setFixedSize(10, 10);
		connect(dot, &QToolButton::clicked, this, [this, i]() { showTip(i); });
		m_dots->addWidget(dot);
	}
	nav->addWidget(m_prev);
	nav->addStretch();
	nav->addLayout(m_dots);
	nav->addSpacing(10);
	nav->addWidget(m_counter);
	nav->addStretch();
	nav->addWidget(m_next);
	layout->addLayout(nav);

	auto atStart = new QCheckBox(tr("Show tips when LMMS starts"), this);
	atStart->setChecked(ConfigManager::inst()->value("ui", "tipsatstart", "0") == "1");
	connect(atStart, &QCheckBox::toggled, this, [](bool on) {
		ConfigManager::inst()->setValue("ui", "tipsatstart", on ? "1" : "0");
	});
	layout->addWidget(atStart);

	connect(m_prev, &QPushButton::clicked, this, [this]() { showTip(m_index - 1); });
	connect(m_next, &QPushButton::clicked, this, [this]() {
		if (m_index + 1 >= m_tips.size()) { close(); }
		else { showTip(m_index + 1); }
	});

	resize(620, 480);
	showTip(0);
}


void TipsDialog::open(QWidget* parent)
{
	if (!s_tips) { s_tips = new TipsDialog(parent); }
	s_tips->show();
	s_tips->raise();
	s_tips->activateWindow();
}


void TipsDialog::showTip(int index)
{
	if (m_tips.isEmpty()) { return; }
	m_index = std::clamp(index, 0, static_cast<int>(m_tips.size()) - 1);
	m_card->setTip(m_tips[m_index]);
	m_counter->setText(QString("%1 / %2").arg(m_index + 1).arg(m_tips.size()));
	m_prev->setEnabled(m_index > 0);
	m_next->setText(m_index + 1 >= m_tips.size() ? tr("Done") : tr("Next"));
	for (int i = 0; i < m_dots->count(); ++i)
	{
		if (auto dot = qobject_cast<QToolButton*>(m_dots->itemAt(i)->widget())) { dot->setChecked(i == m_index); }
	}
	for (int i = 0; i < m_topics->count(); ++i)
	{
		if (auto chip = qobject_cast<QToolButton*>(m_topics->itemAt(i)->widget()))
		{
			chip->setChecked(chip->text() == m_tips[m_index].topic);
		}
	}
}


void TipsDialog::keyPressEvent(QKeyEvent* event)
{
	switch (event->key())
	{
		case Qt::Key_Right: showTip(m_index + 1); return;
		case Qt::Key_Left: showTip(m_index - 1); return;
		default: QDialog::keyPressEvent(event);
	}
}

} // namespace lmms::gui
