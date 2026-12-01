cmake_minimum_required(VERSION 3.20)
project(Reversi20x20 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(reversi_core STATIC
    src/Gracz.cpp src/PC.cpp src/czlowiek.cpp src/gra.cpp
    src/plansza.cpp src/zapis_do_pliku.cpp)
target_include_directories(reversi_core PUBLIC src)
if(MSVC)
    target_compile_options(reversi_core PRIVATE /utf-8 /W4)
else()
    target_compile_options(reversi_core PRIVATE -Wall -Wextra -Wpedantic)
endif()
add_executable(reversi src/Main.cpp)
target_link_libraries(reversi PRIVATE reversi_core)
if(MSVC)
    target_compile_options(reversi PRIVATE /utf-8)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(reversi_tests tests/reversi_tests.cpp)
    target_link_libraries(reversi_tests PRIVATE reversi_core)
    add_test(NAME reversi_rules_and_ai COMMAND reversi_tests)
endif()
