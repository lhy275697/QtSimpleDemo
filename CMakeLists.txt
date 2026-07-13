cmake_minimum_required(VERSION 3.16)
project(MyQtApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(QT_BASE_DIR "E:/environment/frameworks/qt/6.11.1")
if(EXISTS "${QT_BASE_DIR}/mingw_64")
    set(CMAKE_PREFIX_PATH "${QT_BASE_DIR}/mingw_64")
    get_filename_component(QT_VER "${QT_BASE_DIR}" NAME)
    message(STATUS "Qt auto-detected: ${QT_BASE_DIR} (version ${QT_VER})")
else()
    message(FATAL_ERROR "Qt not found under ${QT_BASE_DIR}.")
endif()

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Gui Widgets Sql)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Gui Widgets Sql)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

file(GLOB_RECURSE PROJECT_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
)
list(FILTER PROJECT_SOURCES EXCLUDE REGEX "${CMAKE_BINARY_DIR}/.*")

add_executable(${PROJECT_NAME} WIN32 ${PROJECT_SOURCES})

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Sql
)

find_program(WINDEPLOYQT windeployqt
    HINTS "${Qt${QT_VERSION_MAJOR}_DIR}/../../../bin"
    NO_DEFAULT_PATH
)
if(NOT WINDEPLOYQT)
    message(FATAL_ERROR "windeployqt not found")
endif()

add_custom_target(run
    COMMAND ${CMAKE_COMMAND} -E echo "=== windeployqt ==="
    COMMAND ${WINDEPLOYQT} "./bin/${PROJECT_NAME}.exe"
    COMMAND ${CMAKE_COMMAND} -E echo "=== Launching ${PROJECT_NAME} ==="
    COMMAND "./bin/${PROJECT_NAME}.exe"
    WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
    DEPENDS ${PROJECT_NAME}
    COMMENT "Deploy and run ${PROJECT_NAME}"
)
# CMakeLists.txt 是 CMake 构建系统的配置文件，告诉编译器：
#
# 1. 使用什么编程语言（C++）
# 2. 需要链接哪些 Qt 库（Core、Gui、Widgets）
# 3. 如何找到 Qt 的安装位置
# 4. 输出文件放在哪里