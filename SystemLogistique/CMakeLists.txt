cmake_minimum_required(VERSION 3.16)

project(SystemLogistique VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt packages (Widgets + Sql)
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Sql PrintSupport Charts)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Sql PrintSupport Charts)

# For Qt6
find_package(Qt6 COMPONENTS Widgets Sql PrintSupport QUIET)
if(Qt6_FOUND)
    set(QT_VERSION_MAJOR 6)
    set(QtWidgets_LIB Qt6::Widgets)
    set(QtSql_LIB Qt6::Sql)
    set(QtPrintSupport_LIB Qt6::PrintSupport)
else()
    # Fallback to Qt5
    find_package(Qt5 COMPONENTS Widgets Sql PrintSupport REQUIRED)
    set(QT_VERSION_MAJOR 5)
    set(QtWidgets_LIB Qt5::Widgets)
    set(QtSql_LIB Qt5::Sql)
    set(QtPrintSupport_LIB Qt5::PrintSupport)
endif()


set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        commandewindow.cpp
        commandewindow.h
        commandewindow.ui
        connection.h
        connection.cpp
        livreur.h
        livreur.cpp
        commande.h
        commande.cpp
        qrcodegen/qrcodegen.cpp
        qrcodegen/qrcodegen.hpp
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(SystemLogistique
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        connection.h connection.cpp
        commande.h commande.cpp
        commandewindow.h commandewindow.cpp commandewindow.ui
    )
else()
    if(ANDROID)
        add_library(SystemLogistique SHARED
            ${PROJECT_SOURCES}
        )
    else()
        add_executable(SystemLogistique
            ${PROJECT_SOURCES}

        )
    endif()
endif()

# Link with Widgets + Sql
target_link_libraries(SystemLogistique PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Sql
    Qt${QT_VERSION_MAJOR}::PrintSupport
    Qt${QT_VERSION_MAJOR}::Charts
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.SystemLogistique)
endif()
set_target_properties(SystemLogistique PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS SystemLogistique
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(SystemLogistique)
endif()
