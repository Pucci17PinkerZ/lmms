# Qt Advanced Docking System v5.1.1 (LGPL 2.1, see LICENSE)
# https://github.com/githubuser0xFFFF/Qt-Advanced-Docking-System
# Built here as a small static library for the LMMS FL fork (dockable editors).

set(ADS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")

file(GLOB ADS_SOURCES "${ADS_DIR}/*.cpp")
file(GLOB ADS_HEADERS "${ADS_DIR}/*.h")
if(UNIX AND NOT APPLE)
	list(APPEND ADS_SOURCES "${ADS_DIR}/linux/FloatingWidgetTitleBar.cpp")
	list(APPEND ADS_HEADERS "${ADS_DIR}/linux/FloatingWidgetTitleBar.h")
endif()

add_library(qtadvanceddocking STATIC ${ADS_SOURCES} ${ADS_HEADERS} "${ADS_DIR}/ads.qrc")
set_target_properties(qtadvanceddocking PROPERTIES
	AUTOMOC ON
	AUTORCC ON
	POSITION_INDEPENDENT_CODE ON
	CXX_EXTENSIONS OFF
)
target_compile_features(qtadvanceddocking PUBLIC cxx_std_17)
target_compile_definitions(qtadvanceddocking PUBLIC ADS_STATIC)
target_include_directories(qtadvanceddocking PUBLIC "${ADS_DIR}")
target_link_libraries(qtadvanceddocking PUBLIC
	Qt${QT_VERSION_MAJOR}::Core Qt${QT_VERSION_MAJOR}::Gui Qt${QT_VERSION_MAJOR}::Widgets)

if(UNIX AND NOT APPLE)
	# Linux floating windows use private Qt GUI headers and xcb
	if(QT_VERSION_MAJOR EQUAL 6)
		find_package(Qt6 COMPONENTS GuiPrivate REQUIRED)
		target_link_libraries(qtadvanceddocking PRIVATE Qt6::GuiPrivate)
	else()
		target_include_directories(qtadvanceddocking PRIVATE ${Qt5Gui_PRIVATE_INCLUDE_DIRS})
	endif()
	target_link_libraries(qtadvanceddocking PUBLIC xcb)
endif()
