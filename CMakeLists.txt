cmake_minimum_required(VERSION 4.5)
project(chess_engine CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

set(WARNINGS
    -Wall
    -Wextra
    -Wpedantic
    -Wshadow
    -Wconversion
    -Wno-sign-conversion
)

add_library(engine_core STATIC src/board.cpp src/eval.cpp src/search.cpp)
target_include_directories(engine_core PUBLIC src)
target_compile_options(engine_core PRIVATE ${WARNINGS})

option(ENABLE_SANITIZERS "Enable ASan and UBSan" OFF)
option(ENABLE_ASSERTIONS "Enable libstdc++ assertions" OFF)
option(ENABLE_COVERAGE "Enable coverage instrumentation" OFF)

if(ENABLE_SANITIZERS)
    target_compile_options(engine_core PUBLIC -fsanitize=address,undefined)
    target_link_options(engine_core PUBLIC -fsanitize=address,undefined)
endif()

if(ENABLE_ASSERTIONS)
    target_compile_definitions(engine_core PUBLIC _GLIBCXX_ASSERTIONS)
endif()

if(ENABLE_COVERAGE)
    target_compile_options(engine_core PUBLIC --coverage)
    target_link_options(engine_core PUBLIC --coverage)
endif()

add_executable(engine src/main.cpp)
target_link_libraries(engine PRIVATE engine_core)
target_compile_options(engine PRIVATE ${WARNINGS})

include(CTest)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
