cmake_minimum_required(VERSION 3.15)
project(MistDungeonRPG LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(dungeon
    main.cpp
    Game.cpp
)

if(MSVC)
    target_compile_options(dungeon PRIVATE /W4 /utf-8)
else()
    target_compile_options(dungeon PRIVATE -Wall -Wextra)
endif()