cmake_minimum_required(VERSION 3.17)
project(profiler_win32)

set(CMAKE_CXX_STANDARD 17)

add_executable(profiler_win32 main.cpp
                        Profiler_windows.cpp
                        ../engine/Engine.cpp
                        ../engine/Field.cpp
                        ../engine/Point.cpp
                        ../engine/Profiler.cpp
                        ../bot/MyBot.cpp
                        ../bot/InvalidBot.cpp)