cmake_minimum_required(VERSION 3.10)
project(ChineseChess VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(STATIC_LINK "Link statically for standalone binary" OFF)
if(STATIC_LINK)
    set(CMAKE_EXE_LINKER_FLAGS "-static")
    set(CMAKE_FIND_LIBRARY_SUFFIXES ".a")
endif()

set(SOURCES
    src/main.cpp
    src/core/Piece.cpp
    src/core/Board.cpp
    src/core/Game.cpp
    src/ui/Renderer.cpp
    src/ui/Input.cpp
)

set(HEADERS
    include/utils/Types.h
    include/core/Piece.h
    include/core/Move.h
    include/core/Board.h
    include/core/Game.h
    include/ui/Renderer.h
    include/ui/Input.h
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
