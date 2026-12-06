cmake_minimum_required(VERSION 3.16)
project(Shatranj LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)

add_executable(Shatranj
    src/Piece.cpp
    src/Pawn.cpp
    src/Knight.cpp
    src/Bishop.cpp
    src/Rook.cpp
    src/Queen.cpp
    src/King.cpp
    src/Board.cpp
    src/ChessClock.cpp
    src/Game.cpp
    src/Renderer.cpp
    src/Bot.cpp
    src/main.cpp
)

target_include_directories(Shatranj PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(Shatranj PRIVATE SFML::Graphics SFML::Window SFML::System)

if(MSVC)
    target_compile_options(Shatranj PRIVATE /W4)
else()
    target_compile_options(Shatranj PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_custom_command(TARGET Shatranj POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_CURRENT_SOURCE_DIR}/assets"
    "$<TARGET_FILE_DIR:Shatranj>/assets"
)

add_custom_command(TARGET Shatranj POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/ALGER.TTF"
    "$<TARGET_FILE_DIR:Shatranj>/ALGER.TTF"
)
