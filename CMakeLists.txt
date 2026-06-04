cmake_minimum_required(VERSION 3.16)

project(digital-wardrobe VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Network)

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        resources.qrc
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(digital-wardrobe
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        top_picker.h top_picker.cpp top_picker.ui
        pants_picker.h pants_picker.cpp pants_picker.ui
        item_picker.h item_picker.cpp item_picker.ui
        myownwidget.h myownwidget.cpp myownwidget.ui
        uploadwindow.h uploadwindow.cpp uploadwindow.ui
        startup.h startup.cpp startup.ui
        washingwindow.h washingwindow.cpp washingwindow.ui
        washwidget.h washwidget.cpp washwidget.ui
        savedinfo.h savedinfo.cpp savedinfo.ui
        savedwindow.h savedwindow.cpp savedwindow.ui
        savedwidget.h savedwidget.cpp savedwidget.ui
        savedexapmle.h savedexapmle.cpp savedexapmle.ui
        weatherpopup.h weatherpopup.cpp weatherpopup.ui
        infoforusers.h infoforusers.cpp infoforusers.ui

    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET digital-wardrobe APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(digital-wardrobe SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(digital-wardrobe
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(digital-wardrobe PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.digital-wardrobe)
endif()
set_target_properties(digital-wardrobe PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS digital-wardrobe
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(digital-wardrobe)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/config.ini")
    configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/config.ini"
        "${CMAKE_CURRENT_BINARY_DIR}/config.ini"
        COPYONLY
    )
endif()