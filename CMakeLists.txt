cmake_minimum_required(VERSION 3.16)
project(Shatranj LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(Shatranj
    src/Piece.cpp
    src/Pawn.cpp
    src/Knight.cpp
    src/Bishop.cpp
    src/Rook.cpp
    src/Queen.cpp
    src/King.cpp
    src/Board.cpp
    src/main.cpp
)

target_include_directories(Shatranj PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")

if(MSVC)
    target_compile_options(Shatranj PRIVATE /W4)
else()
    target_compile_options(Shatranj PRIVATE -Wall -Wextra -Wpedantic)
endif()
