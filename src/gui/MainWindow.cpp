/*
 * MainWindow.cpp - implementation of LMMS-main-window
 *
 * Copyright (c) 2004-2014 Tobias Doerffel <tobydox/at/users.sourceforge.net>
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

#include "MainWindow.h"

#include <QApplication>
#include <QCloseEvent>
#include <QDesktopServices>
#include <QDomElement>
#include <QFileInfo>
#include <QMdiArea>
#include <QMenuBar>
#include <QMessageBox>
#include <QShortcut>
#include <QSplitter>
#include <QTimer>

#include <DockWidget.h>

#include "AboutDialog.h"
#include "AutomationEditor.h"
#include "BrowserTree.h"
#include "ControllerRackView.h"
#include "DeprecationHelper.h"
#include "CommandPalette.h"
#include "DockLayout.h"
#include "PanelSwitcher.h"
#include "ProjectBrowser.h"
#include "ShortcutManager.h"
#include "embed.h"
#include "Engine.h"
#include "PatternStore.h"
#include "ExportProjectDialog.h"
#include "FileBrowser.h"
#include "FileDialog.h"
#include "FlLayout.h"
#include "FlSettingsDialog.h"
#include "TipsDialog.h"
#include "WelcomeDialog.h"
#include "HintBar.h"
#include "KeyboardMode.h"
#include "Metronome.h"
#include "MixerLink.h"
#include "MixerView.h"
#include "GuiApplication.h"
#include "ImportFilter.h"
#include "InstrumentTrackView.h"
#include "InstrumentTrackWindow.h"
#include "MicrotunerConfig.h"
#include "PatternEditor.h"
#include "PatternRackBar.h"
#include "PatternCommands.h"
#include "PatternRenameDialog.h"
#include "PianoRoll.h"
#include "PianoView.h"
#include "PluginBrowser.h"
#include "PluginFactory.h"
#include "PluginView.h"
#include "ProjectJournal.h"
#include "ProjectNotes.h"
#include "ProjectRenderer.h"
#include "RecentProjectsMenu.h"
#include "RemotePluginBase.h"
#include "SetupDialog.h"
#include "SideBar.h"
#include "SideBarWidget.h"
#include "SongEditor.h"
#include "SubWindow.h"
#include "TemplatesMenu.h"
#include "TextFloat.h"
#include "ToolButton.h"
#include "ToolPlugin.h"
#include "VersionedSaveDialog.h"

#include "lmmsversion.h"


namespace lmms::gui
{


MainWindow::MainWindow() :
	m_workspace( nullptr ),
	m_toolsMenu( nullptr ),
	m_autoSaveTimer( this ),
	m_viewMenu( nullptr ),
	m_metronomeToggle( 0 ),
	m_session( SessionState::Normal )
{
	setAttribute( Qt::WA_DeleteOnClose );

	auto main_widget = new QWidget(this);
	auto vbox = new QVBoxLayout(main_widget);
	vbox->setSpacing( 0 );
	vbox->setContentsMargins(0, 0, 0, 0);

	auto w = new QWidget(main_widget);
	auto hbox = new QHBoxLayout(w);
	hbox->setSpacing( 0 );
	hbox->setContentsMargins(0, 0, 0, 0);

	auto sideBar = new SideBar(Qt::Vertical, w);

	auto splitter = new QSplitter(Qt::Horizontal, w);
	splitter->setChildrenCollapsible( false );

	ConfigManager* confMgr = ConfigManager::inst();
	bool sideBarOnRight = confMgr->value("ui", "sidebaronright").toInt();

	// Browsers: side bar tabs (classic) or one tree (docking)
	QList<SideBarWidget*> browsers;
	auto addBrowser = [&browsers](SideBarWidget* b) { browsers.append(b); };

	emit initProgress(tr("Preparing plugin browser"));
	addBrowser(new PluginBrowser(splitter));
	emit initProgress(tr("Preparing file browsers"));

	addBrowser(new FileBrowser(FileBrowser::Type::Favorites, ConfigManager::inst()->favoriteItems().join("*"), FileItem::defaultFilters(), "My Favorites",
		embed::getIconPixmap("star").transformed(QTransform().rotate(90)), splitter, false, "", ""));

	addBrowser(new FileBrowser(FileBrowser::Type::Normal,
		confMgr->userProjectsDir() + "*" + confMgr->factoryProjectsDir(), "*.mmp *.mmpz *.xml *.mid *.mpt",
		tr("My Projects"), embed::getIconPixmap("project_file").transformed(QTransform().rotate(90)), splitter, false,
		confMgr->userProjectsDir(), confMgr->factoryProjectsDir()));

	addBrowser(new FileBrowser(FileBrowser::Type::Normal,
		confMgr->userSamplesDir() + "*" + confMgr->factorySamplesDir(), FileItem::defaultFilters(), tr("My Samples"),
		embed::getIconPixmap("sample_file").transformed(QTransform().rotate(90)), splitter, false,
		confMgr->userSamplesDir(), confMgr->factorySamplesDir()));

	addBrowser(new FileBrowser(FileBrowser::Type::Normal,
		confMgr->userPresetsDir() + "*" + confMgr->factoryPresetsDir(), "*.xpf *.cs.xml *.xiz *.lv2", tr("My Presets"),
		embed::getIconPixmap("preset_file").transformed(QTransform().rotate(90)), splitter, false,
		confMgr->userPresetsDir(), confMgr->factoryPresetsDir()));

	addBrowser(new FileBrowser(FileBrowser::Type::Normal, QDir::homePath(), FileItem::defaultFilters(),
		tr("My Home"), embed::getIconPixmap("home").transformed(QTransform().rotate(90)), splitter, false));

	QStringList root_paths;
	QString title = tr("Root Directory");
	bool dirs_as_items = false;

#ifdef LMMS_BUILD_APPLE
	title = tr( "Volumes" );
	root_paths += "/Volumes";
#elif defined(LMMS_BUILD_WIN32)
	title = tr( "My Computer" );
	dirs_as_items = true;
#endif

#if ! defined(LMMS_BUILD_APPLE)
	QFileInfoList drives = QDir::drives();
	for( const QFileInfo & drive : drives )
	{
		root_paths += drive.absolutePath();
	}
#endif

	addBrowser(new FileBrowser(FileBrowser::Type::Normal, root_paths.join("*"), FileItem::defaultFilters(), title,
		embed::getIconPixmap("computer").transformed(QTransform().rotate(90)), splitter, dirs_as_items));

	BrowserTree* browserTree = nullptr;
	if (DockLayout::enabled())
	{
		const char* treeIcons[] = {"tree_instruments", "tree_favorites", "tree_projects", "tree_samples",
			"tree_presets", "tree_home", "tree_root"};
		browserTree = new BrowserTree;
		// FL "Current project" first: what is in the open project
		browserTree->addSection(new ProjectBrowser(browserTree), "tree_current");
		for (int i = 0; i < browsers.size(); ++i)
		{
			browserTree->addSection(browsers[i], i < 7 ? treeIcons[i] : "");
		}
		browserTree->restoreOpenSections();
	}
	else
	{
		for (SideBarWidget* b : browsers) { sideBar->appendTab(b); }
	}

	// Docking on: the browser is a panel, the workspace is the central area.
	// Docking off: classic LMMS (browser + workspace in one splitter).
	if (DockLayout::enabled())
	{
		m_dock = new DockLayout(w);
		m_workspace = new MovableQMdiArea(w);
	}
	else
	{
		m_workspace = new MovableQMdiArea(splitter);
	}

	// Load background
	emit initProgress(tr("Loading background picture"));
	QString backgroundPicFile = ConfigManager::inst()->backgroundPicFile();
	QImage backgroundPic;
	if( !backgroundPicFile.isEmpty() )
	{
		backgroundPic = QImage( backgroundPicFile );
	}
	if( !backgroundPicFile.isNull() )
	{
		m_workspace->setBackground( backgroundPic );
	}
	else
	{
		m_workspace->setBackground( Qt::NoBrush );
	}

	m_workspace->setOption( QMdiArea::DontMaximizeSubWindowOnActivation );
	m_workspace->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
	m_workspace->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

	if (m_dock)
	{
		// Browser panel: all browsers in one tree
		sideBar->hide();
		splitter->hide();
		browserTree->setWindowTitle(tr("Browser"));

		m_dock->setCentral(m_workspace);
		m_dock->addPanel(browserTree, DockLayout::Browser, tr("Browser"), embed::getIconPixmap("tree_home"));
		hbox->addWidget(m_dock->widget());
	}
	else
	{
		hbox->addWidget(sideBar);
		hbox->addWidget(splitter);
	}
	// If the user wants the sidebar on the right, we move the workspace and
	// the splitter to the "left" side, or the first widgets in their list
	if (sideBarOnRight && !m_dock)
	{
		splitter->insertWidget(0, m_workspace);
		hbox->insertWidget(0, splitter);
	}

	// create global-toolbar at the top of our window
	m_toolBar = new QWidget( main_widget );
	m_toolBar->setObjectName( "mainToolbar" );
	m_toolBar->setFixedHeight( 64 );
	m_toolBar->move( 0, 0 );

	// add layout for organizing quite complex toolbar-layouting
	m_toolBarLayout = new QGridLayout( m_toolBar/*, 2, 1*/ );
	m_toolBarLayout->setContentsMargins(0, 0, 0, 0);
	m_toolBarLayout->setSpacing( 0 );

	vbox->addWidget( m_toolBar );
	vbox->addWidget( w );
	setCentralWidget( main_widget );

	m_updateTimer.start( 1000 / 60, this );  // 60 fps

	if( ConfigManager::inst()->value( "ui", "enableautosave" ).toInt() )
	{
		// connect auto save
		connect(&m_autoSaveTimer, SIGNAL(timeout()), this, SLOT(autoSave()));
		m_autoSaveInterval = ConfigManager::inst()->value(
					"ui", "saveinterval" ).toInt() < 1 ?
						DEFAULT_AUTO_SAVE_INTERVAL :
				ConfigManager::inst()->value(
					"ui", "saveinterval" ).toInt();

		// The auto save function mustn't run until there is a project
		// to save or it will run over recover.mmp if you hesitate at the
		// recover messagebox for a minute. It is now started in main.
		// See autoSaveTimerReset() in MainWindow.h
	}

	connect( Engine::getSong(), SIGNAL(playbackStateChanged()),
				this, SLOT(updatePlayPauseIcons()));

	connect(Engine::getSong(), SIGNAL(modified()), SLOT(onSongModified()));
	connect(Engine::getSong(), SIGNAL(projectFileNameChanged()), SLOT(onProjectFileNameChanged()));

	maximized = isMaximized();
	// Keyboard shortcuts are registered in finalize() (ShortcutManager)

	// New projects open in the FL layout (saved projects keep their own layout).
	connect(Engine::getSong(), SIGNAL(projectLoaded()), SLOT(onProjectLoadedLayout()));

	if (ConfigManager::inst()->value("tooltips", "disabled").toInt())
	{
		qApp->installEventFilter(this);
	}

	installEventFilter(this);
}




MainWindow::~MainWindow()
{
	for( PluginView *view : m_tools )
	{
		delete view->model();
		delete view;
	}
	// TODO: Close tools
	// dependencies are such that the editors must be destroyed BEFORE Song is deletect in Engine::destroy
	//   see issue #2015 on github
	delete getGUI()->automationEditor();
	delete getGUI()->pianoRoll();
	delete getGUI()->songEditor();
	// destroy engine which will do further cleanups etc.
	Engine::destroy();
}




void MainWindow::finalize()
{
	resetWindowTitle();

	// FL-style hint bar, just after the song editor's tempo/time/CPU widgets
	// (already added at this point). Column 100 is the toolbar's stretch column:
	// aligned left there, the bar sits next to the CPU meter on any width.
	m_toolBarLayout->addWidget(new HintBar(m_toolBar), 0, 100, 2, 1, Qt::AlignLeft | Qt::AlignVCenter);
	setWindowIcon( embed::getIconPixmap( "icon_small" ) );

	auto addAction = [this](QMenu* menu, std::string_view icon, const QString& text,
		const QKeySequence& shortcut, auto(MainWindow::* slot)()) -> QAction*
	{
#if (QT_VERSION >= QT_VERSION_CHECK(6, 3, 0))
		return menu->addAction(embed::getIconPixmap(icon), text, shortcut, this, slot);
#else
		return menu->addAction(embed::getIconPixmap(icon), text, this, slot, shortcut);
#endif
	};

	// project-popup-menu
	auto project_menu = new QMenu(this);
	menuBar()->addMenu( project_menu )->setText( tr( "&File" ) );

	auto sm = ShortcutManager::inst();
	const QString fileCat = tr("File");
	sm->registerAction("file.new", tr("New project"), fileCat, addAction(project_menu, "project_new", tr("&New"),
		QKeySequence::New, &MainWindow::createNewProject), QKeySequence(QKeySequence::New));

	auto templates_menu = new TemplatesMenu( this );
	project_menu->addMenu(templates_menu);

	sm->registerAction("file.open", tr("Open project"), fileCat, addAction(project_menu, "project_open", tr("&Open..."),
		QKeySequence::Open, &MainWindow::openProject), QKeySequence(QKeySequence::Open));

	project_menu->addMenu(new RecentProjectsMenu(this));

	sm->registerAction("file.save", tr("Save project"), fileCat, addAction(project_menu, "project_save", tr("&Save"),
		QKeySequence::Save, &MainWindow::saveProject), QKeySequence(QKeySequence::Save));

	sm->registerAction("file.saveAs", tr("Save project as"), fileCat, addAction(project_menu, "project_save",
		tr("Save &As..."), keySequence(Qt::CTRL, Qt::SHIFT, Qt::Key_S), &MainWindow::saveProjectAs),
		keySequence(Qt::CTRL, Qt::SHIFT, Qt::Key_S));

	sm->registerAction("file.saveVersion", tr("Save as new version"), fileCat, addAction(project_menu,
		"project_save", tr("Save as New &Version"), keySequence(Qt::CTRL, Qt::ALT, Qt::Key_S),
		&MainWindow::saveProjectAsNewVersion), keySequence(Qt::CTRL, Qt::ALT, Qt::Key_S));

	project_menu->addAction(embed::getIconPixmap("project_save"), tr("Save as default template"),
		this, &MainWindow::saveProjectAsDefaultTemplate);

	project_menu->addSeparator();

	project_menu->addAction(embed::getIconPixmap("project_import"), tr("Import..."),
		this, &MainWindow::onImportProject);

	sm->registerAction("file.export", tr("Export"), fileCat, addAction(project_menu, "project_export",
		tr("E&xport..."), keySequence(Qt::CTRL, Qt::Key_E), &MainWindow::onExportProject),
		keySequence(Qt::CTRL, Qt::Key_E));

	sm->registerAction("file.exportTracks", tr("Export tracks"), fileCat, addAction(project_menu,
		"project_export", tr("Export &Tracks..."), keySequence(Qt::CTRL, Qt::SHIFT, Qt::Key_E),
		&MainWindow::onExportProjectTracks), keySequence(Qt::CTRL, Qt::SHIFT, Qt::Key_E));

	sm->registerAction("file.exportMidi", tr("Export MIDI"), fileCat, addAction(project_menu, "midi_file",
		tr("Export &MIDI..."), keySequence(Qt::CTRL, Qt::Key_M), &MainWindow::onExportProjectMidi),
		keySequence(Qt::CTRL, Qt::Key_M));

	project_menu->addSeparator();

	sm->registerAction("file.quit", tr("Quit"), fileCat, project_menu->addAction(embed::getIconPixmap("exit"),
		tr("&Quit"), qApp, SLOT(closeAllWindows())), keySequence(Qt::CTRL, Qt::Key_Q));

	auto edit_menu = new QMenu(this);
	menuBar()->addMenu( edit_menu )->setText( tr( "&Edit" ) );

	m_undoAction = addAction(edit_menu, "edit_undo", tr("Undo"),
		QKeySequence::Undo, &MainWindow::undo);

	m_redoAction = addAction(edit_menu, "edit_redo", tr("Redo"),
		QKeySequence::Redo, &MainWindow::redo);

	sm->registerAction("edit.undo", tr("Undo"), tr("Edit"), m_undoAction, QKeySequence(QKeySequence::Undo));
	sm->registerAction("edit.redo", tr("Redo"), tr("Edit"), m_redoAction, QKeySequence(QKeySequence::Redo));

	edit_menu->addSeparator();
	edit_menu->addAction(embed::getIconPixmap("microtuner"), tr("Scales and keymaps"),
		this, SLOT(toggleMicrotunerWin()));
	edit_menu->addAction(embed::getIconPixmap("setup_general"), tr("LMMS settings (audio, MIDI, paths)"),
		this, SLOT(showSettingsDialog()));

	connect(edit_menu, SIGNAL(aboutToShow()), this, SLOT(updateUndoRedoButtons()));

	// FL: the Patterns menu, between Edit and View
	auto patternsMenu = new QMenu(this);
	menuBar()->addMenu(patternsMenu)->setText(tr("&Patterns"));
	connect(patternsMenu, &QMenu::aboutToShow, this, [this, patternsMenu]() { PatternCommands::fillMenu(patternsMenu, this); });

	m_viewMenu = new QMenu( this );
	menuBar()->addMenu( m_viewMenu )->setText( tr( "&View" ) );
	connect( m_viewMenu, SIGNAL(aboutToShow()),
		 this, SLOT(updateViewMenu()));
	connect( m_viewMenu, SIGNAL(triggered(QAction*)), this,
		SLOT(updateConfig(QAction*)));
	updateViewMenu();

	createSettingsMenu();
	registerWindowShortcuts();

	m_toolsMenu = new QMenu( this );
	for( const Plugin::Descriptor* desc : getPluginFactory()->descriptors(Plugin::Type::Tool) )
	{
		m_toolsMenu->addAction( desc->logo->pixmap(), desc->displayName );
		m_tools.push_back( ToolPlugin::instantiate( desc->name, /*this*/nullptr )
						   ->createView(this) );
	}
	if( !m_toolsMenu->isEmpty() )
	{
		menuBar()->addMenu( m_toolsMenu )->setText( tr( "&Tools" ) );
		connect( m_toolsMenu, SIGNAL(triggered(QAction*)),
					this, SLOT(showTool(QAction*)));
	}


	// help-popup-menu
	auto help_menu = new QMenu(this);
	menuBar()->addMenu( help_menu )->setText( tr( "&Help" ) );
	// May use offline help
	if( true )
	{
		help_menu->addAction( embed::getIconPixmap( "help" ),
						tr( "Online Help" ),
						this, SLOT(browseHelp()));
	}
	else
	{
		help_menu->addAction( embed::getIconPixmap( "help" ),
							tr( "Help" ),
							this, SLOT(help()));
	}

	help_menu->addSeparator();
	help_menu->addAction( embed::getIconPixmap( "icon_small" ), tr( "About" ),
				  this, SLOT(aboutLMMS()));

	// create tool-buttons
	auto project_new = new ToolButton(
		embed::getIconPixmap("project_new"), tr("Create new project"), this, SLOT(createNewProject()), m_toolBar);

	auto project_new_from_template = new ToolButton(embed::getIconPixmap("project_new_from_template"),
		tr("Create new project from template"), this, SLOT(emptySlot()), m_toolBar);
	project_new_from_template->setMenu( templates_menu );
	project_new_from_template->setPopupMode( ToolButton::InstantPopup );

	auto project_open = new ToolButton(
		embed::getIconPixmap("project_open"), tr("Open existing project"), this, SLOT(openProject()), m_toolBar);

	auto project_open_recent = new ToolButton(embed::getIconPixmap("project_open_recent"),
		tr("Recently opened projects"), this, SLOT(emptySlot()), m_toolBar);
	project_open_recent->setMenu( new RecentProjectsMenu(this) );
	project_open_recent->setPopupMode( ToolButton::InstantPopup );

	auto project_save = new ToolButton(
		embed::getIconPixmap("project_save"), tr("Save current project"), this, SLOT(saveProject()), m_toolBar);

	auto project_export = new ToolButton(
		embed::getIconPixmap("project_export"), tr("Export current project"), this, SLOT(onExportProject()), m_toolBar);

	m_metronomeToggle = new ToolButton(
				embed::getIconPixmap( "metronome" ),
				tr( "Metronome" ),
				this, SLOT(onToggleMetronome()),
							m_toolBar );
	m_metronomeToggle->setCheckable(true);
	m_metronomeToggle->setChecked(Engine::getSong()->metronome().active());

	m_toolBarLayout->setColumnMinimumWidth( 0, 5 );
	m_toolBarLayout->addWidget( project_new, 0, 1 );
	m_toolBarLayout->addWidget( project_new_from_template, 0, 2 );
	m_toolBarLayout->addWidget( project_open, 0, 3 );
	m_toolBarLayout->addWidget( project_open_recent, 0, 4 );
	m_toolBarLayout->addWidget( project_save, 0, 5 );
	m_toolBarLayout->addWidget( project_export, 0, 6 );
	m_toolBarLayout->addWidget( m_metronomeToggle, 0, 7 );

	// FL "Typing keyboard to piano" (Ctrl+T): lit = letters play notes,
	// off = letters are tools (P B D T C E Z Y) in the piano roll and playlist
	auto typing = new ToolButton(embed::getIconPixmap("typing_piano"), tr("Typing keyboard plays notes (Ctrl+T)"),
		nullptr, nullptr, m_toolBar);
	typing->setCheckable(true);
	typing->setChecked(KeyboardMode::inst()->typingToPiano());
	connect(typing, &ToolButton::clicked, this, [](bool on) { KeyboardMode::inst()->setTypingToPiano(on); });
	connect(KeyboardMode::inst(), &KeyboardMode::changed, typing, &ToolButton::setChecked);
	// Right side, after [1]..[4] (columns 8+ hold the song editor LCDs)
	m_toolBarLayout->addWidget(typing, 0, 102, 2, 1, Qt::AlignRight | Qt::AlignVCenter);


	// window-toolbar
	auto song_editor_window = new ToolButton(embed::getIconPixmap("songeditor"), tr("Song Editor"), this,
		SLOT(toggleSongEditorWin()), m_toolBar);

	auto pattern_editor_window = new ToolButton(embed::getIconPixmap("pattern_track_btn"),
		tr("Pattern Editor"), this, SLOT(togglePatternEditorWin()), m_toolBar);

	auto piano_roll_window = new ToolButton(
		embed::getIconPixmap("piano"), tr("Piano Roll"), this, SLOT(togglePianoRollWin()), m_toolBar);

	auto automation_editor_window = new ToolButton(embed::getIconPixmap("automation"),
		tr("Automation Editor"), this, SLOT(toggleAutomationEditorWin()), m_toolBar);

	auto mixer_window = new ToolButton(
		embed::getIconPixmap("mixer"), tr("Mixer"), this, SLOT(toggleMixerWin()), m_toolBar);

	auto controllers_window = new ToolButton(embed::getIconPixmap("controller"),
		tr("Show/hide controller rack"), this, SLOT(toggleControllerRack()), m_toolBar);

	auto project_notes_window = new ToolButton(embed::getIconPixmap("project_notes"),
		tr("Show/hide project notes"), this, SLOT(toggleProjectNotesWin()), m_toolBar);

	m_toolBarLayout->addWidget( song_editor_window, 1, 1 );
	m_toolBarLayout->addWidget( pattern_editor_window, 1, 2 );
	m_toolBarLayout->addWidget( piano_roll_window, 1, 3 );
	m_toolBarLayout->addWidget( automation_editor_window, 1, 4 );
	m_toolBarLayout->addWidget( mixer_window, 1, 5 );
	m_toolBarLayout->addWidget( controllers_window, 1, 6 );
	m_toolBarLayout->addWidget( project_notes_window, 1, 7 );
	m_toolBarLayout->setColumnStretch( 100, 1 );

	// [1] [2] [3] [4]: top right, above the editor panels
	m_toolBarLayout->addWidget(new PanelSwitcher(m_toolBar), 0, 101, 2, 1, Qt::AlignRight | Qt::AlignVCenter);

	// setup-dialog opened before?
	if( !ConfigManager::inst()->value( "app", "configured" ).toInt() )
	{
		ConfigManager::inst()->setValue( "app", "configured", "1" );
		// no, so show it that user can setup everything
		SetupDialog sd;
		sd.exec();
	}
	// look whether the audio engine failed to start the audio device selected by the
	// user and is using AudioDummy as a fallback
	// or the audio device is set to invalid one
	else if( Engine::audioEngine()->audioDevStartFailed() || !AudioEngine::isAudioDevNameValid(
		ConfigManager::inst()->value( "audioengine", "audiodev" ) ) )
	{
		QMessageBox::critical(nullptr, "Audio device setup failed",
			tr("Failed to setup audio device for playback. Try adjusting your audio device settings (e.g. the sample rate), then restart LMMS."));

		// if so, offer the audio settings section of the setup dialog
		SetupDialog sd( SetupDialog::ConfigTab::AudioSettings );
		sd.exec();
	}

	// Add editor subwindows (or dock panels)
	addEditorPanel(getGUI()->automationEditor(), DockLayout::Automation, tr("Automation"),
		embed::getIconPixmap("automation"));
	addEditorPanel(getGUI()->patternEditor(), DockLayout::PatternEditor, tr("Pattern"),
		embed::getIconPixmap("pattern_track_btn"));
	addEditorPanel(getGUI()->pianoRoll(), DockLayout::PianoRoll, tr("Piano Roll"),
		embed::getIconPixmap("piano"));
	addWindowedWidget(getGUI()->songEditor());

	if (m_dock)
	{
		// The playlist fills the central area; plugin windows float over it
		getGUI()->songEditor()->parentWidget()->show();
		getGUI()->songEditor()->parentWidget()->showMaximized();
		if (!m_dock->restoreState())
		{
			m_dock->applyPreset(ConfigManager::inst()->value("ui", "dockpreset", "hjkl"));
		}
		// FL ripple: instrument color / name follow to its mixer channel
		MixerLink::inst()->watch(Engine::getSong());
		MixerLink::inst()->watch(Engine::patternStore());
		// First start: choose a layout (then tips); later: tips if wanted
		QTimer::singleShot(800, this, [this]() { WelcomeDialog::showIfFirstStart(this); });
	}
	else
	{
		getGUI()->automationEditor()->parentWidget()->hide();
		getGUI()->patternEditor()->parentWidget()->move(610, 5);
		getGUI()->patternEditor()->parentWidget()->hide();
		getGUI()->pianoRoll()->parentWidget()->move(5, 5);
		getGUI()->pianoRoll()->parentWidget()->hide();
		getGUI()->songEditor()->parentWidget()->move(5, 5);
		getGUI()->songEditor()->parentWidget()->show();
	}

	// reset window title every time we change the state of a subwindow to show the correct title
	for( const QMdiSubWindow * subWindow : workspace()->subWindowList() )
	{
		connect( subWindow, SIGNAL(windowStateChanged(Qt::WindowStates,Qt::WindowStates)), this, SLOT(resetWindowTitle()));
	}
}


int MainWindow::addWidgetToToolBar( QWidget * _w, int _row, int _col )
{
	int col = ( _col == -1 ) ? m_toolBarLayout->columnCount() + 7 : _col;
	if( _w->height() > 32 || _row == -1 )
	{
		m_toolBarLayout->addWidget( _w, 0, col, 2, 1 );
	}
	else
	{
		m_toolBarLayout->addWidget( _w, _row, col );
	}
	return( col );
}




void MainWindow::addSpacingToToolBar( int _size )
{
	m_toolBarLayout->setColumnMinimumWidth( m_toolBarLayout->columnCount() +
								7, _size );
}




SubWindow* MainWindow::addWindowedWidget(QWidget *w, Qt::WindowFlags windowFlags)
{
	// wrap the widget in our own *custom* window that patches some errors in QMdiSubWindow
	auto win = new SubWindow(m_workspace->viewport(), windowFlags);
	connect(this, &MainWindow::detachAllSubWindows, win, &SubWindow::setDetached);
	win->setWidget(w);

	if (w)
	{
		// TODO: somehow make this work on any setWidget
		connect(w, &QWidget::destroyed, win, &SubWindow::deleteLater);

		if (w->sizeHint().isValid())
		{
			auto titleBarHeight = win->titleBarHeight();
			auto frameWidth = win->frameWidth();
			QSize delta(2* frameWidth, titleBarHeight + frameWidth);
			win->resize(delta + w->sizeHint());
		}
	}

	m_workspace->addSubWindow(win);
	return win;
}



void MainWindow::createSettingsMenu()
{
	auto menu = new QMenu(this);
	menuBar()->addMenu(menu)->setText(tr("&Settings"));
	auto sm = ShortcutManager::inst();
	const QString cat = tr("Settings");

	sm->registerAction("settings.open", tr("Settings"), cat,
		menu->addAction(embed::getIconPixmap("setup_general"), tr("Settings..."),
			this, [this]() { FlSettingsDialog::open(this, FlSettingsDialog::Page::Theme); }),
		keySequence(Qt::CTRL, Qt::Key_Comma));
	sm->registerAction("settings.theme", tr("Theme"), cat,
		menu->addAction(embed::getIconPixmap("colorize"), tr("Theme..."),
			this, [this]() { FlSettingsDialog::open(this, FlSettingsDialog::Page::Theme); }), {});
	sm->registerAction("settings.shortcuts", tr("Keyboard shortcuts"), cat,
		menu->addAction(embed::getIconPixmap("edit_rename"), tr("Keyboard shortcuts..."),
			this, [this]() { FlSettingsDialog::open(this, FlSettingsDialog::Page::Shortcuts); }), {});
	sm->registerAction("settings.size", tr("Interface size"), cat,
		menu->addAction(embed::getIconPixmap("zoom"), tr("Interface size..."),
			this, [this]() { FlSettingsDialog::open(this, FlSettingsDialog::Page::Size); }), {});
	sm->registerAction("settings.controls", tr("Knobs and faders style"), cat,
		menu->addAction(embed::getIconPixmap("master_volume"), tr("Knobs and faders..."),
			this, [this]() { FlSettingsDialog::open(this, FlSettingsDialog::Page::Controls); }), {});

	if (m_dock)
	{
		auto layoutMenu = menu->addMenu(embed::getIconPixmap("songeditor"), tr("Layout"));
		for (const QString& id : DockLayout::presetIds())
		{
			if (id == "custom") { continue; } // own entry below
			sm->registerAction("layout.preset." + id, tr("Layout: %1").arg(DockLayout::presetName(id)),
				tr("Layout"), layoutMenu->addAction(DockLayout::presetName(id),
					this, [this, id]() { m_dock->applyPreset(id); }), {});
		}
		layoutMenu->addSeparator();
		sm->registerAction("layout.saveCustom", tr("Save current layout as My layout"), tr("Layout"),
			layoutMenu->addAction(tr("Save current layout as My layout"), this, [this]() {
				m_dock->saveCustom();
				TextFloat::displayMessage(tr("Layout"), tr("Saved as \"My layout\". Ctrl+Alt+L or Settings > Layout to come back to it."),
					embed::getIconPixmap("songeditor"), 3000);
			}), {});
		sm->registerAction("layout.custom", tr("Layout: My layout"), tr("Layout"),
			layoutMenu->addAction(tr("My layout"), this, [this]() { m_dock->applyPreset("custom"); }), {});
		sm->registerAction("layout.settings", tr("Choose a layout"), tr("Layout"),
			layoutMenu->addAction(tr("Choose..."),
				this, [this]() { FlSettingsDialog::open(this, FlSettingsDialog::Page::Layout); }), {});
	}

	menu->addSeparator();
	sm->registerAction("help.tips", tr("Tips"), tr("Help"),
		menu->addAction(embed::getIconPixmap("hint"), tr("Tips and shortcuts..."),
			this, [this]() { TipsDialog::open(this); }), QKeySequence(Qt::Key_F1));
	menu->addSeparator();
	menu->addAction(embed::getIconPixmap("setup_audio"), tr("LMMS settings (audio, MIDI, paths)..."),
		this, SLOT(showSettingsDialog()));
}




void MainWindow::registerWindowShortcuts()
{
	auto sm = ShortcutManager::inst();
	const QString win = tr("Windows");

	sm->add("window.song", tr("Song Editor"), win, keySequence(Qt::CTRL, Qt::Key_1), this,
		[this]() { toggleSongEditorWin(); }, embed::getIconPixmap("songeditor"));
	sm->add("window.pattern", tr("Pattern Editor"), win, keySequence(Qt::CTRL, Qt::Key_2), this,
		[this]() { togglePatternEditorWin(); }, embed::getIconPixmap("pattern_track_btn"));
	sm->add("window.pianoRoll", tr("Piano Roll"), win, keySequence(Qt::CTRL, Qt::Key_3), this,
		[this]() { togglePianoRollWin(); }, embed::getIconPixmap("piano"));
	sm->add("window.automation", tr("Automation Editor"), win, keySequence(Qt::CTRL, Qt::Key_4), this,
		[this]() { toggleAutomationEditorWin(); }, embed::getIconPixmap("automation"));
	sm->add("window.mixer", tr("Mixer"), win, keySequence(Qt::CTRL, Qt::Key_5), this,
		[this]() { toggleMixerWin(); }, embed::getIconPixmap("mixer"));
	sm->add("window.controllers", tr("Controller rack"), win, keySequence(Qt::CTRL, Qt::Key_6), this,
		[this]() { toggleControllerRack(); }, embed::getIconPixmap("controller"));
	sm->add("window.notes", tr("Project notes"), win, keySequence(Qt::CTRL, Qt::Key_7), this,
		[this]() { toggleProjectNotesWin(); }, embed::getIconPixmap("project_notes"));

	// FL Studio window keys
	sm->add("fl.playlist", tr("Playlist (FL key)"), win, QKeySequence(Qt::Key_F5), this,
		[this]() { onF5Pressed(); });
	sm->add("fl.pattern", tr("Pattern Editor (FL key)"), win, QKeySequence(Qt::Key_F6), this,
		[this]() { togglePatternEditorWin(); });
	sm->add("fl.pianoRoll", tr("Piano Roll (FL key)"), win, QKeySequence(Qt::Key_F7), this,
		[this]() { togglePianoRollWin(); });
	sm->add("fl.mixer", tr("Mixer (FL key)"), win, QKeySequence(Qt::Key_F9), this,
		[this]() { toggleMixerWin(); });

	// [1] [2] [3] [4]
	const char* panelNames[4] = {
		QT_TR_NOOP("Panel 1: Pattern Editor"), QT_TR_NOOP("Panel 2: Piano Roll"),
		QT_TR_NOOP("Panel 3: Mixer"), QT_TR_NOOP("Panel 4: Song Editor")};
	const Qt::Key digits[4] = {Qt::Key_1, Qt::Key_2, Qt::Key_3, Qt::Key_4};
	for (int i = 0; i < 4; ++i)
	{
		sm->add(QString("panel.%1").arg(i + 1), tr(panelNames[i]), win, keySequence(Qt::ALT, digits[i]), this,
			[this, i]() {
				if (i == 3) { toggleSongEditorWin(); }
				else if (QWidget* w = PanelSwitcher::panelWidget(i)) { toggleWindow(w); }
			});
	}

	sm->add("keyboard.typingPiano", tr("Typing keyboard plays notes / letters are tools"), tr("General"),
		keySequence(Qt::CTRL, Qt::Key_T), this, []() {
			KeyboardMode::inst()->toggle();
			TextFloat::displayMessage(tr("Typing keyboard"),
				KeyboardMode::inst()->typingToPiano()
					? tr("Letters play notes in the piano roll.")
					: tr("Letters are tools: P draw, B paint, D delete, T mute, C cut, E select, Z zoom, Y play."),
				embed::getIconPixmap("typing_piano"), 3000);
		}, embed::getIconPixmap("typing_piano"));
	// Patterns, FL keys: F4 new (with name), F2 name + color, Alt+C clone
	const QString pat = tr("Patterns");
	// FL F4: the next empty pattern (a new one if none), then its name and color
	sm->add("pattern.new", tr("Next empty pattern"), pat, QKeySequence(Qt::Key_F4), this, [this]() {
		PatternCommands::findEmpty(false, true, this);
	}, embed::getIconPixmap("add_pattern_track"));
	sm->add("pattern.firstEmpty", tr("First empty pattern"), pat, keySequence(Qt::SHIFT, Qt::Key_F4), this,
		[this]() { PatternCommands::findEmpty(true, true, this); });
	sm->add("pattern.insert", tr("Insert a pattern before the current one"), pat,
		keySequence(Qt::SHIFT, Qt::CTRL, Qt::Key_Insert), this, []() { PatternCommands::insertOne(); });
	sm->add("pattern.rename", tr("Rename / recolor pattern (F2 again: next color)"), pat, QKeySequence(Qt::Key_F2),
		this, [this]() {
			// F2 again in the rename window: next color (FL)
			if (auto dialog = qobject_cast<PatternRenameDialog*>(QApplication::activeWindow()))
			{
				dialog->nextColor();
				return;
			}
			// In the mixer, F2 keeps renaming the selected channel
			for (QWidget* w = QApplication::focusWidget(); w; w = w->parentWidget())
			{
				if (qobject_cast<MixerView*>(w))
				{
					QKeyEvent press(QEvent::KeyPress, Qt::Key_F2, Qt::NoModifier);
					QApplication::sendEvent(w, &press);
					return;
				}
			}
			PatternRenameDialog::openForCurrentPattern(this);
		}, embed::getIconPixmap("edit_rename"));
	sm->add("pattern.clone", tr("Clone pattern"), pat, keySequence(Qt::ALT, Qt::Key_C), this,
		[]() { getGUI()->patternEditor()->m_editor->cloneClip(); },
		embed::getIconPixmap("clone_pattern_track_clip"));

	// FL F8: plugin picker (instruments, added to the pattern editor)
	sm->add("window.pluginPicker", tr("Add an instrument (plugin picker)"), win, QKeySequence(Qt::Key_F8), this,
		[this]() {
			QMenu menu(this);
			menu.setObjectName("pluginPicker");
			menu.addSection(tr("Add to the pattern editor"));
			PatternRackBar::fillInstrumentMenu(&menu, Engine::patternStore());
			if (menu.exec(QCursor::pos())) { showEditorWindow(getGUI()->patternEditor()); }
		}, embed::getIconPixmap("tree_instruments"));
	// FL Alt+F12: close all plugin / instrument windows (editors stay)
	auto closePlugins = [this]() {
		QWidget* playlist = getGUI()->songEditor()->parentWidget();
		for (QMdiSubWindow* sub : workspace()->subWindowList())
		{
			if (sub == playlist || DockLayout::dockOf(sub->widget())) { continue; }
			if (sub->isVisible() || (sub->widget() && sub->widget()->isVisible())) { sub->hide(); }
		}
	};
	sm->add("window.closePlugins", tr("Close all plugin windows"), win, keySequence(Qt::ALT, Qt::Key_F12), this,
		closePlugins);
	// FL F12: close all windows (plugins and panels; the playlist stays in the middle)
	sm->add("window.closeAll", tr("Close all windows"), win, QKeySequence(Qt::Key_F12), this,
		[this, closePlugins]() {
			closePlugins();
			for (QWidget* w : {static_cast<QWidget*>(getGUI()->patternEditor()), static_cast<QWidget*>(getGUI()->pianoRoll()),
				static_cast<QWidget*>(getGUI()->automationEditor()), static_cast<QWidget*>(getGUI()->mixerView())})
			{
				if (DockLayout::dockOf(w)) { DockLayout::hidePanel(w); }
				else if (w->parentWidget()) { w->parentWidget()->hide(); }
			}
		});
	// FL Ctrl+F: search in the browser
	if (m_dock)
	{
		sm->add("browser.search", tr("Search in the browser"), win, keySequence(Qt::CTRL, Qt::Key_F), this,
			[this]() {
				if (auto panel = m_dock->panel(DockLayout::Browser)) { panel->toggleView(true); }
				if (auto tree = findChild<BrowserTree*>()) { tree->focusSearch(); }
			});
	}
	sm->add("view.fullscreen", tr("Full screen"), tr("View"), QKeySequence(Qt::Key_F11), this,
		[this]() { toggleFullscreen(); }, embed::getIconPixmap("fullscreen"));
	sm->add("app.commandPalette", tr("Command palette"), tr("General"), keySequence(Qt::CTRL, Qt::Key_Tab), this,
		[this]() { CommandPalette::open(this); });

	if (m_dock)
	{
		sm->add("window.browser", tr("Browser (left tree)"), win, keySequence(Qt::ALT, Qt::Key_F8), this,
			[this]() {
				if (auto panel = m_dock->panel(DockLayout::Browser))
				{
					panel->toggleView(panel->isClosed());
				}
			}, embed::getIconPixmap("tree_home"));
	}

	const QString lay = tr("Layout");
	sm->add("layout.reset", tr("Arrange windows again"), lay, keySequence(Qt::CTRL, Qt::SHIFT, Qt::Key_H), this,
		[this]() { arrangeFlLayout(); });
	// Older LMMS FL key for the same thing
	sm->add("layout.resetOld", tr("Arrange windows again (old key)"), lay, keySequence(Qt::CTRL, Qt::SHIFT, Qt::Key_L),
		this, [this]() { arrangeFlLayout(); });
	if (m_dock)
	{
		sm->add("layout.next", tr("Next layout"), lay, keySequence(Qt::CTRL, Qt::ALT, Qt::Key_L), this,
			[this]() { m_dock->nextPreset(); });
		const struct { const char* id; const char* name; Qt::Key key; } moves[] = {
			{"layout.moveLeft", QT_TR_NOOP("Move panel left"), Qt::Key_Left},
			{"layout.moveRight", QT_TR_NOOP("Move panel right"), Qt::Key_Right},
			{"layout.moveUp", QT_TR_NOOP("Move panel up"), Qt::Key_Up},
			{"layout.moveDown", QT_TR_NOOP("Move panel down"), Qt::Key_Down},
		};
		for (const auto& m : moves)
		{
			const Qt::Key key = m.key;
			sm->add(m.id, tr(m.name), lay, keySequence(Qt::CTRL, Qt::ALT, key), this,
				[this, key]() { m_dock->moveFocusedPanel(key); });
		}
	}
}




void MainWindow::addEditorPanel(QWidget* w, const QString& id, const QString& title, const QPixmap& icon)
{
	if (m_dock) { m_dock->addPanel(w, id, title, icon); }
	else { addWindowedWidget(w); }
}




void MainWindow::showEditorWindow(QWidget* w)
{
	if (!w) { return; }
	if (DockLayout::dockOf(w)) { DockLayout::showPanel(w); }
	else if (w->parentWidget()) { w->parentWidget()->show(); }
}




void MainWindow::setAllSubWindowsDetached(bool detached)
{
	emit detachAllSubWindows(detached);
}


void MainWindow::resetWindowTitle()
{
	QString title(tr( "Untitled" ));

	if( Engine::getSong()->projectFileName() != "" )
	{
		title = QFileInfo( Engine::getSong()->projectFileName()
							).completeBaseName();
	}

	if( Engine::getSong()->isModified() )
	{
		title += '*';
	}

	if( getSession() == SessionState::Recover )
	{
		title += " - " + tr( "Recover session. Please save your work!" );
	}

	setWindowTitle( title + " - " + tr( "LMMS %1" ).arg( LMMS_VERSION ) );
}




bool MainWindow::mayChangeProject(bool stopPlayback)
{
	if( stopPlayback )
	{
		Engine::getSong()->stop();
	}

	if( !Engine::getSong()->isModified() && getSession() != SessionState::Recover )
	{
		return( true );
	}

	// Separate message strings for modified and recovered files
	QString messageTitleRecovered = tr( "Recovered project not saved" );
	QString messageRecovered = tr( "This project was recovered from the "
					"previous session. It is currently "
					"unsaved and will be lost if you don't "
					"save it. Do you want to save it now?" );

	QString messageTitleUnsaved = tr( "Project not saved" );
	QString messageUnsaved = tr( "The current project was modified since "
					"last saving. Do you want to save it "
								"now?" );

	const auto& title = getSession() == SessionState::Recover
		? messageTitleRecovered
		: messageTitleUnsaved;

	const auto& text = getSession() == SessionState::Recover
		? messageRecovered
		: messageUnsaved;

	const auto buttons = QMessageBox::Save
		| QMessageBox::Discard
		| QMessageBox::Cancel;

	auto mb = QMessageBox{QMessageBox::Question, title, text, buttons, this};
	int answer = mb.exec();

	if( answer == QMessageBox::Save )
	{
		return( saveProject() );
	}
	else if( answer == QMessageBox::Discard )
	{
		if( getSession() == SessionState::Recover )
		{
			sessionCleanup();
		}
		return( true );
	}

	return( false );
}




void MainWindow::clearKeyModifiers()
{
	m_keyMods.m_ctrl = false;
	m_keyMods.m_shift = false;
	m_keyMods.m_alt = false;
}




void MainWindow::saveWidgetState(QWidget* w, QDomElement& de)
{
	// Dock panels: the layout lives in the user config, not in the project
	if (DockLayout::dockOf(w)) { return; }

	// TODO: Only use one of these
	auto win = qobject_cast<SubWindow*>(w);
	if (!win)
	{
		// Fall back on parent
		win = qobject_cast<SubWindow*>(w->parentWidget());
		if (!win)
		{
			// Still could not find the window - soft fail
			return;
		}
	}

	de.setAttribute("visible", bool{win->widget() && win->widget()->isVisible()});
	de.setAttribute("maximized", win->isMaximized());

	QRect normalGeometry = win->getTrueNormalGeometry();
	de.setAttribute("x", normalGeometry.x());
	de.setAttribute("y", normalGeometry.y() );
	de.setAttribute("width", normalGeometry.width());
	de.setAttribute("height", normalGeometry.height());
}

void MainWindow::restoreWidgetState(QWidget* w, const QDomElement& de)
{
	if (DockLayout::dockOf(w)) { return; }
	// With docking, the playlist always fills the central area. SongEditor passes its
	// window (SongEditorWindow); its SubWindow is checked too in case a caller passes it.
	if (DockLayout::instance() && getGUI() && getGUI()->songEditor()
		&& (w == getGUI()->songEditor() || w == getGUI()->songEditor()->parentWidget()))
	{
		return;
	}

	// TODO: Only use one of these
	auto win = qobject_cast<SubWindow*>(w);
	if (!win)
	{
		// Fall back on parent
		win = qobject_cast<SubWindow*>(w->parentWidget());

		// Still could not find the window - soft fail
		if (!win) { return; }
	}

	const auto normalGeometry = QRect{
		de.attribute("x").toInt(),
		de.attribute("y").toInt(),
		de.attribute("width").toInt(),
		de.attribute("height").toInt(),
	};

	// First restore the window, as attempting to resize a maximized window can cause graphical glitches.
	win->setWindowState(win->windowState() & ~(Qt::WindowMaximized | Qt::WindowMinimized));

	// Then resize it. `QWidget::setGeometry` adjusts the size if it is invalid / under the minimum size.
	win->setGeometry(normalGeometry);

	// Set the window to its correct "maximized?" state.
	auto winState = win->windowState();
	winState.setFlag(Qt::WindowMaximized, de.attribute("maximized").toInt());
	win->setWindowState(winState);

	if (const auto visible = de.attribute("visible"); !visible.isEmpty())
	{
		win->setVisible(visible.toInt());
	}
}

void MainWindow::emptySlot()
{
}



void MainWindow::createNewProject()
{
	if( mayChangeProject(true) )
	{
		Engine::getSong()->createNewProject();
	}
}




void MainWindow::openProject()
{
	if( mayChangeProject(false) )
	{
		FileDialog ofd( this, tr( "Open Project" ), "", tr( "LMMS (*.mmp *.mmpz)" ) );

		ofd.setDirectory( ConfigManager::inst()->userProjectsDir() );
		ofd.setFileMode( FileDialog::ExistingFiles );
		if( ofd.exec () == QDialog::Accepted &&
						!ofd.selectedFiles().isEmpty() )
		{
			Song *song = Engine::getSong();

			song->stop();
			setCursor( Qt::WaitCursor );
			song->loadProject( ofd.selectedFiles()[0] );
			setCursor( Qt::ArrowCursor );
		}
	}
}




bool MainWindow::saveProject()
{
	if( Engine::getSong()->projectFileName() == "" )
	{
		return( saveProjectAs() );
	}
	else if( this->guiSaveProject() )
	{
		if( getSession() == SessionState::Recover )
		{
			sessionCleanup();
		}
		return true;
	}
	return false;
}




bool MainWindow::saveProjectAs()
{
	auto optionsWidget = new SaveOptionsWidget(Engine::getSong()->getSaveOptions());
	VersionedSaveDialog sfd( this, optionsWidget, tr( "Save Project" ), "",
			tr( "LMMS Project" ) + " (*.mmpz *.mmp);;" +
				tr( "LMMS Project Template" ) + " (*.mpt)" );
	QString f = Engine::getSong()->projectFileName();
	if( f != "" )
	{
		sfd.setDirectory( QFileInfo( f ).absolutePath() );
		sfd.selectFile( QFileInfo( f ).fileName() );
	}
	else
	{
		sfd.setDirectory( ConfigManager::inst()->userProjectsDir() );
	}

	// Don't write over file with suffix if no suffix is provided.
	QString suffix = ConfigManager::inst()->value( "app",
							"nommpz" ).toInt() == 0
						? "mmpz"
						: "mmp" ;
	sfd.setDefaultSuffix( suffix );

	if( sfd.exec () == FileDialog::Accepted &&
		!sfd.selectedFiles().isEmpty() && sfd.selectedFiles()[0] != "" )
	{
		QString fname = sfd.selectedFiles()[0] ;
		if( sfd.selectedNameFilter().contains( "(*.mpt)" ) )
		{
			// Remove the default suffix
			fname.remove( "." + suffix );
			if( !sfd.selectedFiles()[0].endsWith( ".mpt" ) )
			{
				if( VersionedSaveDialog::fileExistsQuery( fname + ".mpt",
						tr( "Save project template" ) ) )
				{
					fname += ".mpt";
				}
			}
		}
		if( this->guiSaveProjectAs( fname ) )
		{
			if( getSession() == SessionState::Recover )
			{
				sessionCleanup();
			}
			return true;
		}
	}
	return false;
}




bool MainWindow::saveProjectAsNewVersion()
{
	QString fileName = Engine::getSong()->projectFileName();
	if( fileName == "" )
	{
		return saveProjectAs();
	}
	else
	{
		do 		VersionedSaveDialog::changeFileNameVersion( fileName, true );
		while 	( QFile( fileName ).exists() );

		return this->guiSaveProjectAs( fileName );
	}
}




void MainWindow::saveProjectAsDefaultTemplate()
{
	QString defaultTemplate = ConfigManager::inst()->userTemplateDir() + "default.mpt";

	QFileInfo fileInfo(defaultTemplate);
	if (fileInfo.exists())
	{
		if (QMessageBox::warning(this,
					 tr("Overwrite default template?"),
					 tr("This will overwrite your current default template."),
					 QMessageBox::Ok,
					 QMessageBox::Cancel) != QMessageBox::Ok)
		{
			return;
		}
	}

	Engine::getSong()->saveProjectFile( defaultTemplate );
}




void MainWindow::showSettingsDialog()
{
	SetupDialog sd;
	sd.exec();
}




void MainWindow::aboutLMMS()
{
	AboutDialog(this).exec();
}




void MainWindow::help()
{
	QMessageBox::information( this, tr( "Help not available" ),
				  tr( "Currently there's no help "
						  "available in LMMS.\n"
						  "Please visit "
						  "http://lmms.sf.net/wiki "
						  "for documentation on LMMS." ),
				  QMessageBox::Ok );
}




void MainWindow::toggleWindow( QWidget *window, bool forceShow )
{
	// Dock panel: shown (open + front tab) -> hide it, otherwise show + focus it.
	// Same rule as the lit [1]..[4] buttons: lit = pressing hides.
	if (DockLayout::dockOf(window))
	{
		if (forceShow || !DockLayout::isPanelShown(window))
		{
			DockLayout::showPanel(window);
		}
		else
		{
			DockLayout::hidePanel(window);
			refocus();
		}
		return;
	}

	// All "windows" should be inside a SubWindow, because the use of activeSubWindow() depends on it
	auto parent = dynamic_cast<QMdiSubWindow*>(window->parentWidget());
	if (parent == nullptr) { return; }

	if( forceShow ||
		m_workspace->activeSubWindow() != parent ||
		parent->isHidden() )
	{
		parent->show();
		window->show();
		if (window->isEnabled()) { window->setFocus(); }
		else { m_workspace->setActiveSubWindow(parent); }
	}
	else
	{
		parent->hide();
		refocus();
	}
}



void MainWindow::toggleFullscreen()
{
	if ( !isFullScreen() )
	{
		maximized = isMaximized();
		showFullScreen();
	}
	else
	{
		maximized ? showMaximized() : showNormal();
	}
}



/*
 * When an editor window with focus is toggled off, attempt to set focus
 * to the next visible editor window, or if none are visible, set focus
 * to the parent window.
 */
void MainWindow::refocus()
{
	const auto gui = getGUI();

	// Attempt to set the focus on the first of these editors that is not hidden...
	for (auto editorParent : { gui->songEditor()->parentWidget(), gui->patternEditor()->parentWidget(),
		gui->pianoRoll()->parentWidget(), gui->automationEditor()->parentWidget() })
	{
		if (!editorParent->isHidden())
		{
			editorParent->setFocus();
			return;
		}
	}

	// ... otherwise set the focus on the main window.
	this->setFocus();
}




void MainWindow::togglePatternEditorWin( bool forceShow )
{
	toggleWindow( getGUI()->patternEditor(), forceShow );
}




void MainWindow::toggleSongEditorWin()
{
	toggleWindow( getGUI()->songEditor() );
}




void MainWindow::toggleProjectNotesWin()
{
	toggleWindow( getGUI()->getProjectNotes() );
}




void MainWindow::togglePianoRollWin()
{
	toggleWindow( getGUI()->pianoRoll() );
}




void MainWindow::toggleAutomationEditorWin()
{
	toggleWindow( getGUI()->automationEditor() );
}




void MainWindow::toggleMixerWin()
{
	toggleWindow( getGUI()->mixerView() );
}



void MainWindow::toggleMicrotunerWin()
{
	toggleWindow( getGUI()->getMicrotunerConfig() );
}




void MainWindow::updateViewMenu()
{
	m_viewMenu->clear();
	// TODO: get current visibility for these and indicate in menu?
	// Not that it's straight visible <-> invisible, more like
	// not on top -> top <-> invisible
	m_viewMenu->addAction(embed::getIconPixmap( "songeditor" ),
			      tr( "Song Editor" ) + "\tF5 / Ctrl+1",
			      this, SLOT(toggleSongEditorWin())
		);
	m_viewMenu->addAction(embed::getIconPixmap("pattern_track"),
					tr("Pattern Editor") + "\tF6 / Ctrl+2",
					this, SLOT(togglePatternEditorWin())
		);
	m_viewMenu->addAction(embed::getIconPixmap( "piano" ),
			      tr( "Piano Roll" ) + "\tF7 / Ctrl+3",
			      this, SLOT(togglePianoRollWin())
		);
	m_viewMenu->addAction(embed::getIconPixmap( "automation" ),
			      tr( "Automation Editor" ) + "\tCtrl+4",
			      this,
			      SLOT(toggleAutomationEditorWin())
		);
	m_viewMenu->addAction(embed::getIconPixmap( "mixer" ),
			      tr( "Mixer" ) + "\tF9 / Ctrl+5",
			      this, SLOT(toggleMixerWin())
		);
	m_viewMenu->addAction(embed::getIconPixmap( "controller" ),
			      tr( "Controller Rack" ) + "\tCtrl+6",
			      this, SLOT(toggleControllerRack())
		);
	m_viewMenu->addAction(embed::getIconPixmap( "project_notes" ),
			      tr( "Project Notes" ) + "\tCtrl+7",
			      this, SLOT(toggleProjectNotesWin())
		);

	m_viewMenu->addSeparator();

	m_viewMenu->addAction(tr("FL layout") + "\tCtrl+Shift+L",
				this, SLOT(arrangeFlLayout())
		);
	m_viewMenu->addAction(embed::getIconPixmap( "fullscreen" ),
				tr( "Fullscreen" ) + "\tF11",
				this, SLOT(toggleFullscreen())
		);

	m_viewMenu->addSeparator();

	auto detachAllAction = m_viewMenu->addAction(embed::getIconPixmap("detach"),
		tr("Detach all subwindows"),
		this, [this](){ setAllSubWindowsDetached(true); },
		QKeySequence{Qt::CTRL | Qt::SHIFT | Qt::Key_D}
	);
	auto attachAllAction = m_viewMenu->addAction(embed::getIconPixmap("detach"),
		tr("Attach all subwindows"),
		this, [this](){ setAllSubWindowsDetached(false); },
		QKeySequence{Qt::CTRL | Qt::ALT | Qt::SHIFT | Qt::Key_D}
	);

	detachAllAction->setShortcutContext(Qt::ApplicationShortcut);
	attachAllAction->setShortcutContext(Qt::ApplicationShortcut);

	m_viewMenu->addSeparator();

	// Here we should put all look&feel -stuff from configmanager
	// that is safe to change on the fly. There is probably some
	// more elegant way to do this.
	auto qa = new QAction(tr("Smooth scroll"), this);
	qa->setData("smoothscroll");
	qa->setCheckable( true );
	qa->setChecked( ConfigManager::inst()->value( "ui", "smoothscroll" ).toInt() );
	m_viewMenu->addAction(qa);

	// Not yet.
	/* qa = new QAction(tr( "One instrument track window" ), this);
	qa->setData("oneinstrument");
	qa->setCheckable( true );
	qa->setChecked( ConfigManager::inst()->value( "ui", "oneinstrumenttrackwindow" ).toInt() );
	m_viewMenu->addAction(qa);
	*/

	qa = new QAction(tr( "Enable note labels in piano roll" ), this);
	qa->setData("printnotelabels");
	qa->setCheckable( true );
	qa->setChecked( ConfigManager::inst()->value( "ui", "printnotelabels" ).toInt() );
	m_viewMenu->addAction(qa);

}




void MainWindow::updateConfig( QAction * _who )
{
	QString tag = _who->data().toString();
	bool checked = _who->isChecked();

	if (tag == "tooltips")
	{
		ConfigManager::inst()->setValue( "tooltips", "disabled",
						 QString::number(!checked) );

		if (checked) { qApp->removeEventFilter(this); }
		else { qApp->installEventFilter(this); }

	}
	else if ( tag == "smoothscroll" )
	{
		ConfigManager::inst()->setValue( "ui", "smoothscroll",
						 QString::number(checked) );
	}
	else if ( tag == "oneinstrument" )
	{
		ConfigManager::inst()->setValue( "ui", "oneinstrumenttrackwindow",
						 QString::number(checked) );
	}
	else if ( tag == "printnotelabels" )
	{
		ConfigManager::inst()->setValue( "ui", "printnotelabels",
						 QString::number(checked) );
	}
}



void MainWindow::onToggleMetronome()
{
	Engine::getSong()->metronome().setActive(m_metronomeToggle->isChecked());
}




void MainWindow::arrangeFlLayout()
{
	if (m_dock) { m_dock->applyPreset(m_dock->currentPreset()); }
	else { gui::applyFlLayout(m_workspace); }
}




void MainWindow::onF5Pressed()
{
	// F5 keeps its old job (refresh) when the file browser has the focus.
	for (QWidget* w = QApplication::focusWidget(); w; w = w->parentWidget())
	{
		if (qobject_cast<FileBrowser*>(w))
		{
			// reloadTree is a private slot of FileBrowser: call it by name.
			QMetaObject::invokeMethod(w, "reloadTree");
			return;
		}
	}
	toggleSongEditorWin();
}




void MainWindow::onProjectLoadedLayout()
{
	// The song still has the loaded file name here. Templates get it cleared
	// just after projectLoaded(); real projects keep it.
	const QString loaded = Engine::getSong()->projectFileName();

	// Crash recovery also loads "as a template": keep the restored windows.
	if (loaded == ConfigManager::inst()->recoveryFile()) { return; }

	applyLayoutWhenNewProject(loaded, 0);
}




void MainWindow::applyLayoutWhenNewProject(const QString& loaded, int tries)
{
	QTimer::singleShot(tries == 0 ? 0 : 50, this, [this, loaded, tries]()
	{
		Song* song = Engine::getSong();
		// Still loading (e.g. an error dialog is open): try again a bit later.
		if (song->isLoadingProject() && tries < 200)
		{
			applyLayoutWhenNewProject(loaded, tries + 1);
			return;
		}
		if (m_dock)
		{
			// Panels keep the user layout; only the playlist fills the center again
			if (auto win = getGUI()->songEditor()->parentWidget()) { win->show(); win->showMaximized(); }
			return;
		}
		if (!song->projectFileName().isEmpty()) { return; } // a real project file

		arrangeFlLayout();

		// The window may still be maximizing at startup: if the workspace
		// size changes in the next moment, arrange once more.
		const QSize sizeNow = m_workspace->viewport()->size();
		QTimer::singleShot(600, this, [this, sizeNow]()
		{
			if (m_workspace->viewport()->size() != sizeNow
				&& Engine::getSong()->projectFileName().isEmpty())
			{
				arrangeFlLayout();
			}
		});
	});
}




void MainWindow::toggleControllerRack()
{
	toggleWindow( getGUI()->getControllerRackView() );
}




void MainWindow::updatePlayPauseIcons()
{
	getGUI()->songEditor()->setPauseIcon( false );
	getGUI()->automationEditor()->setPauseIcon( false );
	getGUI()->patternEditor()->setPauseIcon( false );
	getGUI()->pianoRoll()->setPauseIcon( false );

	if( Engine::getSong()->isPlaying() )
	{
		switch( Engine::getSong()->playMode() )
		{
			case Song::PlayMode::Song:
				getGUI()->songEditor()->setPauseIcon( true );
				break;

			case Song::PlayMode::AutomationClip:
				getGUI()->automationEditor()->setPauseIcon( true );
				break;

			case Song::PlayMode::Pattern:
				getGUI()->patternEditor()->setPauseIcon( true );
				break;

			case Song::PlayMode::MidiClip:
				getGUI()->pianoRoll()->setPauseIcon( true );
				break;

			default:
				break;
		}
	}
}


void MainWindow::updateUndoRedoButtons()
{
	// when the edit menu is shown, grey out the undo/redo buttons if there's nothing to undo/redo
	// else, un-grey them
	m_undoAction->setEnabled(Engine::projectJournal()->canUndo());
	m_redoAction->setEnabled(Engine::projectJournal()->canRedo());
}



void MainWindow::undo()
{
	Engine::projectJournal()->undo();
}




void MainWindow::redo()
{
	Engine::projectJournal()->redo();
}




void MainWindow::closeEvent( QCloseEvent * _ce )
{
	if( mayChangeProject(true) )
	{
		if (m_dock) { m_dock->saveState(); }
		// delete recovery file
		if( ConfigManager::inst()->
				value( "ui", "enableautosave" ).toInt() )
		{
			sessionCleanup();
			_ce->accept();
		}
	}
	else
	{
		_ce->ignore();
	}
}




void MainWindow::sessionCleanup()
{
	// delete recover session files
	QFile::remove( ConfigManager::inst()->recoveryFile() );
	setSession( SessionState::Normal );
}




bool MainWindow::eventFilter(QObject* watched, QEvent* event)
{
	const auto isWinDeactivate = [](QEvent* event) -> bool
	{
		if (event->type() == QEvent::WindowDeactivate) { return true; }

		if (event->type() == QEvent::FocusOut)
		{
			auto* fe = static_cast<QFocusEvent*>(event);
			switch (fe->reason())
			{
			case Qt::ActiveWindowFocusReason: [[fallthrough]];
			case Qt::PopupFocusReason: [[fallthrough]];
			case Qt::OtherFocusReason:
				return true;
			default:
				break;
			}
		}

		return false;
	};

	// Clear modifiers when the window has been unfocused (install event filter on the window itself)
	if (dynamic_cast<MainWindow*>(watched) != nullptr && isWinDeactivate(event))
	{
		clearKeyModifiers();
		return QObject::eventFilter(watched, event);
	}

	// Block tooltips globally (install event filter on QApplication instance)
	if (event->type() == QEvent::ToolTip) { return true; }

	return QObject::eventFilter(watched, event);
}




void MainWindow::keyPressEvent( QKeyEvent * _ke )
{
	switch( _ke->key() )
	{
		case Qt::Key_Control: m_keyMods.m_ctrl = true; break;
		case Qt::Key_Shift: m_keyMods.m_shift = true; break;
		case Qt::Key_Alt: m_keyMods.m_alt = true; break;
		case Qt::Key_Space:
		{
			if (Editor::lastPlayedEditor() != nullptr)
			{
				if (m_keyMods.m_shift) { Editor::lastPlayedEditor()->togglePause(); }
				else { Editor::lastPlayedEditor()->togglePlayStop(); }
			}
			break;
		}
		default:
		{
			InstrumentTrackWindow * w =
						InstrumentTrackView::topLevelInstrumentTrackWindow();
			if( w )
			{
				w->pianoView()->keyPressEvent( _ke );
			}
			if( !_ke->isAccepted() )
			{
				QMainWindow::keyPressEvent( _ke );
			}
		}
	}
}




void MainWindow::keyReleaseEvent( QKeyEvent * _ke )
{
	switch( _ke->key() )
	{
		case Qt::Key_Control: m_keyMods.m_ctrl = false; break;
		case Qt::Key_Shift: m_keyMods.m_shift = false; break;
		case Qt::Key_Alt: m_keyMods.m_alt = false; break;
		default:
			if( InstrumentTrackView::topLevelInstrumentTrackWindow() )
			{
				InstrumentTrackView::topLevelInstrumentTrackWindow()->
					pianoView()->keyReleaseEvent( _ke );
			}
			if( !_ke->isAccepted() )
			{
				QMainWindow::keyReleaseEvent( _ke );
			}
	}
}




void MainWindow::timerEvent( QTimerEvent * _te)
{
	emit periodicUpdate();
}





void MainWindow::showTool( QAction * _idx )
{
	PluginView * p = m_tools[m_toolsMenu->actions().indexOf( _idx )];
	p->show();
	showEditorWindow(p);
	p->setFocus();
}




void MainWindow::browseHelp()
{
	// file:// alternative for offline help
	QString url = "https://lmms.io/documentation/";
	QDesktopServices::openUrl( url );
	// TODO: Handle error
}




void MainWindow::autoSave()
{
	if( !Engine::getSong()->isExporting() &&
		!Engine::getSong()->isLoadingProject() &&
		!RemotePluginBase::isMainThreadWaiting() &&
		!QApplication::mouseButtons() &&
		( ConfigManager::inst()->value( "ui",
				"enablerunningautosave" ).toInt() ||
			! Engine::getSong()->isPlaying() ) )
	{
		Engine::getSong()->saveProjectFile(ConfigManager::inst()->recoveryFile());
		autoSaveTimerReset();  // Reset timer
	}
	else
	{
		// try again in 10 seconds
		if( getAutoSaveTimerInterval() != m_autoSaveShortTime )
		{
			autoSaveTimerReset( m_autoSaveShortTime );
		}
	}
}

void MainWindow::onExportProjectMidi()
{
	FileDialog efd( this );

	efd.setFileMode( FileDialog::AnyFile );

	QStringList types;
	types << tr("MIDI File (*.mid)");
	efd.setNameFilters( types );
	QString base_filename;
	QString const & projectFileName = Engine::getSong()->projectFileName();
	if( !projectFileName.isEmpty() )
	{
		efd.setDirectory( QFileInfo( projectFileName ).absolutePath() );
		base_filename = QFileInfo( projectFileName ).completeBaseName();
	}
	else
	{
		efd.setDirectory( ConfigManager::inst()->userProjectsDir() );
		base_filename = tr( "untitled" );
	}
	efd.selectFile( base_filename + ".mid" );
	efd.setDefaultSuffix( "mid");
	efd.setWindowTitle( tr( "Select file for project-export..." ) );

	efd.setAcceptMode( FileDialog::AcceptSave );


	if( efd.exec() == QDialog::Accepted && !efd.selectedFiles().isEmpty() && !efd.selectedFiles()[0].isEmpty() )
	{
		const QString suffix = ".mid";

		QString export_filename = efd.selectedFiles()[0];
		if (!export_filename.endsWith(suffix)) export_filename += suffix;

		Engine::getSong()->exportProjectMidi(export_filename);
	}
}

void MainWindow::exportProject(bool multiExport)
{
	QString const & projectFileName = Engine::getSong()->projectFileName();

	FileDialog efd( getGUI()->mainWindow() );

	if ( multiExport )
	{
		efd.setFileMode( FileDialog::Directory);
		efd.setWindowTitle( tr( "Select directory for writing exported tracks..." ) );
		if( !projectFileName.isEmpty() )
		{
			efd.setDirectory( QFileInfo( projectFileName ).absolutePath() );
		}
	}
	else
	{
		efd.setFileMode( FileDialog::AnyFile );
		int idx = 0;
		QStringList types;
		while( ProjectRenderer::fileEncodeDevices[idx].m_fileFormat != ProjectRenderer::ExportFileFormat::Count)
		{
			if(ProjectRenderer::fileEncodeDevices[idx].isAvailable()) {
				types << tr(ProjectRenderer::fileEncodeDevices[idx].m_description);
			}
			++idx;
		}
		efd.setNameFilters( types );
		QString baseFilename;
		if( !projectFileName.isEmpty() )
		{
			efd.setDirectory( QFileInfo( projectFileName ).absolutePath() );
			baseFilename = QFileInfo( projectFileName ).completeBaseName();
		}
		else
		{
			efd.setDirectory( ConfigManager::inst()->userProjectsDir() );
			baseFilename = tr( "untitled" );
		}
		efd.selectFile( baseFilename + ProjectRenderer::fileEncodeDevices[0].m_extension );
		efd.setWindowTitle( tr( "Select file for project-export..." ) );
	}

	QString suffix = "wav";
	efd.setDefaultSuffix( suffix );
	efd.setAcceptMode( FileDialog::AcceptSave );

	if( efd.exec() == QDialog::Accepted && !efd.selectedFiles().isEmpty() &&
					 !efd.selectedFiles()[0].isEmpty() )
	{

		QString exportFileName = efd.selectedFiles()[0];
		if ( !multiExport )
		{
			int stx = efd.selectedNameFilter().indexOf( "(*." );
			int etx = efd.selectedNameFilter().indexOf( ")" );

			if ( stx > 0 && etx > stx )
			{
				// Get first extension from selected dropdown.
				// i.e. ".wav" from "WAV-File (*.wav), Dummy-File (*.dum)"
				suffix = efd.selectedNameFilter().mid( stx + 2, etx - stx - 2 ).split( " " )[0].trimmed();

				Qt::CaseSensitivity cs = Qt::CaseSensitive;
#if defined(LMMS_BUILD_APPLE) || defined(LMMS_BUILD_WIN32)
				cs = Qt::CaseInsensitive;
#endif
				exportFileName.remove( "." + suffix, cs );
				if ( efd.selectedFiles()[0].endsWith( suffix ) )
				{
					if( VersionedSaveDialog::fileExistsQuery( exportFileName + suffix,
							tr( "Save project" ) ) )
					{
						exportFileName += suffix;
					}
				}
			}
		}

		ExportProjectDialog epd(exportFileName,
			multiExport ? ExportProjectDialog::Mode::ExportTracks : ExportProjectDialog::Mode::ExportProject,
			getGUI()->mainWindow());
		epd.exec();
	}
}

void MainWindow::handleSaveResult(QString const & filename, bool songSavedSuccessfully)
{
	if (songSavedSuccessfully)
	{
		TextFloat::displayMessage( tr( "Project saved" ), tr( "The project %1 is now saved.").arg( filename ),
				embed::getIconPixmap( "project_save", 24, 24 ), 2000 );
		ConfigManager::inst()->addRecentlyOpenedProject(filename);
		resetWindowTitle();
	}
	else
	{
		TextFloat::displayMessage( tr( "Project NOT saved." ), tr( "The project %1 was not saved!" ).arg(filename),
				embed::getIconPixmap( "error" ), 4000 );
	}
}

bool MainWindow::guiSaveProject()
{
	Song * song = Engine::getSong();
	bool const songSaveResult = song->guiSaveProject();
	handleSaveResult(song->projectFileName(), songSaveResult);

	return songSaveResult;
}

bool MainWindow::guiSaveProjectAs( const QString & filename )
{
	Song * song = Engine::getSong();
	bool const songSaveResult = song->guiSaveProjectAs(filename);
	handleSaveResult(filename, songSaveResult);

	return songSaveResult;
}

void MainWindow::onExportProject()
{
	this->exportProject();
}

void MainWindow::onExportProjectTracks()
{
	this->exportProject(true);
}

void MainWindow::onImportProject()
{
	Song * song = Engine::getSong();

	if (song)
	{
		FileDialog ofd( nullptr, tr( "Import file" ),
				ConfigManager::inst()->userProjectsDir(),
				tr("MIDI sequences") +
				" (*.mid *.midi *.rmi);;" +
				tr("Hydrogen projects") +
				" (*.h2song);;" +
				tr("All file types") +
				" (*.*)");

		ofd.setFileMode( FileDialog::ExistingFiles );
		if( ofd.exec () == QDialog::Accepted && !ofd.selectedFiles().isEmpty() )
		{
			ImportFilter::import( ofd.selectedFiles()[0], song );
		}

		song->setLoadOnLaunch(false);
	}
}

void MainWindow::onSongModified()
{
	// Only update the window title if the code is executed from the GUI main thread.
	// The assumption seems to be that the Song can also be set as modified from other
	// threads. This is not a good design! Copied from the original implementation of
	// Song::setModified.
	if(QThread::currentThread() == this->thread())
	{
		this->resetWindowTitle();
	}
}

void MainWindow::onProjectFileNameChanged()
{
	this->resetWindowTitle();
}


MainWindow::MovableQMdiArea::MovableQMdiArea(QWidget* parent) :
	QMdiArea(parent),
	m_isBeingMoved(false),
	m_lastX(0),
	m_lastY(0)
{}

void MainWindow::MovableQMdiArea::mousePressEvent(QMouseEvent* event)
{
	const auto pos = position(event);
	m_lastX = pos.x();
	m_lastY = pos.y();
	m_isBeingMoved = true;
	setCursor(Qt::ClosedHandCursor);
}

void MainWindow::MovableQMdiArea::mouseMoveEvent(QMouseEvent* event)
{
	if (m_isBeingMoved == false) { return; }

	int minXBoundary = window()->width() - 100;
	int maxXBoundary = 100;
	int minYBoundary = window()->height() - 100;
	int maxYBoundary = 100;

	int minX = minXBoundary;
	int maxX = maxXBoundary;
	int minY = minYBoundary;
	int maxY = maxYBoundary;

	auto subWindows = subWindowList();
	for (auto* curWindow : subWindows)
	{
		if (curWindow->isVisible())
		{
			minX = std::min(minX, curWindow->x());
			maxX = std::max(maxX, curWindow->x() + curWindow->width());
			minY = std::min(minY, curWindow->y());
			maxY = std::max(maxY, curWindow->y() + curWindow->height());
		}
	}

	const auto pos = position(event);
	int scrollX = m_lastX - pos.x();
	int scrollY = m_lastY - pos.y();

	scrollX = scrollX < 0 && minX >= minXBoundary ? 0 : scrollX;
	scrollX = scrollX > 0 && maxX <= maxXBoundary ? 0 : scrollX;
	scrollY = scrollY < 0 && minY >= minYBoundary ? 0 : scrollY;
	scrollY = scrollY > 0 && maxY <= maxYBoundary ? 0 : scrollY;

	for (auto* curWindow : subWindows)
	{
		// if widgets are maximized, then they shouldn't be moved
		// moving a maximized window's normalGeometry is not implemented because of difficulties
		if (curWindow->isMaximized() == false)
		{
			curWindow->move(curWindow->x() - scrollX, curWindow->y() - scrollY);
		}
	}

	m_lastX = pos.x();
	m_lastY = pos.y();
}

void MainWindow::MovableQMdiArea::mouseReleaseEvent(QMouseEvent* event)
{
	setCursor(Qt::ArrowCursor);
	m_isBeingMoved = false;
}

} // namespace lmms::gui
