cmake_minimum_required(VERSION 3.22)

project(qopenremote LANGUAGES CXX VERSION 2.0)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAXE_CXX_FLAGS} -Wall -Werror")
set(QT_QML_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Network WebSockets Quick Gui)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Network WebSockets Quick Gui)

find_package(Qt6 REQUIRED COMPONENTS Core)

file(GLOB_RECURSE SOURCES
    ${CMAKE_CURRENT_LIST_DIR}/src/*.cpp
    ${CMAKE_CURRENT_LIST_DIR}/src/*.h
)

file(GLOB_RECURSE QML_FILES
    RELATIVE ${CMAKE_CURRENT_LIST_DIR}
    QOpenRemote/*.qml
)

add_library(${PROJECT_NAME} SHARED)

qt_add_qml_module(${PROJECT_NAME}
    URI QOpenRemote
    VERSION 1.0

    QML_FILES ${QML_FILES}
    SOURCES ${SOURCES}
)

set_target_properties(${PROJECT_NAME} PROPERTIES
    SOVERSION ${PROJECT_VERSION}
    WINDOWS_EXPORT_ALL_SYMBOLS ON
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Quick
    Qt${QT_VERSION_MAJOR}::WebSockets
)
target_link_libraries(${PROJECT_NAME} PUBLIC Qt${QT_VERSION_MAJOR}::Network)

target_compile_definitions(${PROJECT_NAME} PRIVATE QOPENREMOTE_LIBRARY)

target_include_directories(${PROJECT_NAME} PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/>
    $<INSTALL_INTERFACE:src/>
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
