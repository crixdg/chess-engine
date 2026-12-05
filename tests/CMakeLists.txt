include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.tar.gz
    SYSTEM
)
FetchContent_MakeAvailable(googletest)

add_executable(
    engine_tests
    fen_tests.cpp
    attack_tests.cpp
    move_gen_tests.cpp
    eval_tests.cpp
    search_tests.cpp
)
target_link_libraries(engine_tests PRIVATE engine_core GTest::gtest_main)
target_compile_options(engine_tests PRIVATE ${WARNINGS})

include(GoogleTest)
gtest_discover_tests(engine_tests)
