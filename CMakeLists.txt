cmake_minimum_required(VERSION 3.22)

project(qopenremote LANGUAGES CXX VERSION 2.0)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(QT_QML_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAXE_CXX_FLAGS} -Wall -Werror")

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Network WebSockets Quick Gui)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Network WebSockets Quick Gui)

find_package(Qt6 REQUIRED COMPONENTS Core)

add_library(${PROJECT_NAME} SHARED
    src/qopenremote_global.h

    src/websocketserver.cpp
    src/websocketserver.h
    src/jsonadapter.cpp
    src/jsonadapter.h
    src/listmodel.cpp
    src/listmodel.h
    src/json.cpp
    src/json.h

    src/setting.cpp
    src/setting.h
    src/sortfilterproxylistmodel.cpp
    src/sortfilterproxylistmodel.h
    src/quicktestengine.cpp
    src/quicktestengine.h
    src/quicktestrecorder.cpp
    src/quicktestrecorder.h

    src/desktopservice.cpp
    src/desktopservice.h
    src/enumutil.cpp
    src/enumutil.h
    src/loggingtool.cpp
    src/loggingtool.h
    src/logrecord.cpp
    src/logrecord.h
    src/deletionutils.h
    src/variantutils.cpp
    src/variantutils.h
    src/objectregistry.cpp
    src/objectregistry.h
    src/connectionutils.cpp
    src/connectionutils.h 
)

qt_add_qml_module(${PROJECT_NAME}
    URI QOpenRemote
    VERSION 1.0
    SOURCES
        src/linkpreview.cpp
        src/linkpreview.h
        src/linkpreviewservice.cpp
        src/linkpreviewservice.h
)

set_target_properties(${PROJECT_NAME} PROPERTIES
    SOVERSION ${PROJECT_VERSION}
    WINDOWS_EXPORT_ALL_SYMBOLS ON
)

target_include_directories(${PROJECT_NAME} PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/>
    $<INSTALL_INTERFACE:src/>
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Quick
    Qt${QT_VERSION_MAJOR}::WebSockets
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    Qt${QT_VERSION_MAJOR}::Network
)

target_compile_definitions(${PROJECT_NAME} PRIVATE
    QOPENREMOTE_LIBRARY
)

include(GNUInstallDirs)

install(TARGETS ${PROJECT_NAME}
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

include(CTest)
option(QOPENREMOTE_BUILD_TESTING "Force building qopenremote test even as a subproject" OFF)

if (BUILD_TESTING AND (CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME OR QOPENREMOTE_BUILD_TESTING))
    add_subdirectory(tests)
endif()
