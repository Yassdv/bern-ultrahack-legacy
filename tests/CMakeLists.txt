# Unit tests for the parts of Bern Ultrahack that don't need the game (rules, hack data, replay files).
# Runs on Linux in CI: cmake -S tests -B build-tests && cmake --build build-tests && ctest --test-dir build-tests
cmake_minimum_required(VERSION 3.25)
project(BernTests CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
# same versions as Geode 5.11.2
FetchContent_Declare(GeodeResult GIT_REPOSITORY https://github.com/geode-sdk/result GIT_TAG v1.4.1 GIT_SHALLOW TRUE SYSTEM)
FetchContent_MakeAvailable(GeodeResult)
FetchContent_Declare(matjson GIT_REPOSITORY https://github.com/geode-sdk/json GIT_TAG v3.3.1 GIT_SHALLOW TRUE SYSTEM)
FetchContent_MakeAvailable(matjson)

set(ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)
add_executable(bern-tests
    main.cpp
    rules_test.cpp
    hack_test.cpp
    replay_test.cpp
    ${ROOT}/src/core/Hack.cpp
    ${ROOT}/src/core/Rules.cpp
    ${ROOT}/src/modules/replay/ReplayFormat.cpp
)
target_include_directories(bern-tests PRIVATE ${ROOT}/src)
target_link_libraries(bern-tests PRIVATE mat-json)
target_compile_options(bern-tests PRIVATE -Wall -Wextra -Werror -Wno-missing-field-initializers -fsanitize=address,undefined -fno-sanitize-recover=all)
target_link_options(bern-tests PRIVATE -fsanitize=address,undefined)

enable_testing()
add_test(NAME bern-tests COMMAND bern-tests)
