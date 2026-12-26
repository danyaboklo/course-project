cmake_minimum_required(VERSION 3.16)
project(GeneApp VERSION 0.9.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(geneapp_core
    app/cpp/src/Model.cpp
    app/cpp/src/Json.cpp
    app/cpp/src/Application.cpp
)
target_include_directories(geneapp_core PUBLIC app/cpp/include)
add_executable(geneapp app/cpp/src/main.cpp app/cpp/src/HttpServer.cpp)
target_link_libraries(geneapp PRIVATE geneapp_core)
if(WIN32)
    target_link_libraries(geneapp PRIVATE ws2_32)
endif()
if(MSVC)
    target_compile_options(geneapp_core PUBLIC /utf-8 /W4)
else()
    target_compile_options(geneapp_core PUBLIC -Wall -Wextra -Wpedantic)
endif()
add_custom_target(geneapp_assets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/app/web" "$<TARGET_FILE_DIR:geneapp>/web"
)
add_dependencies(geneapp_assets geneapp)

option(GENEAPP_DESKTOP "Build the Qt desktop shell if Qt 6 is installed" ON)
if(GENEAPP_DESKTOP)
    find_package(Qt6 QUIET COMPONENTS Widgets WebEngineWidgets)
    if(Qt6_FOUND)
        add_executable(geneapp-desktop WIN32 app/cpp/desktop/main.cpp)
        target_link_libraries(geneapp-desktop PRIVATE Qt6::Widgets Qt6::WebEngineWidgets)
        add_dependencies(geneapp-desktop geneapp_assets)
        if(MSVC)
            target_compile_options(geneapp-desktop PRIVATE /utf-8)
        endif()
    else()
        message(STATUS "Qt 6 WebEngineWidgets unavailable; build the browser-based C++ app.")
    endif()
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(geneapp_tests app/cpp/tests/test_model.cpp)
    target_link_libraries(geneapp_tests PRIVATE geneapp_core)
    add_test(NAME geneapp_core COMMAND geneapp_tests)
endif()
