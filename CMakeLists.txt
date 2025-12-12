cmake_minimum_required(VERSION 3.15)
project(Laba7_oop LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic -pthread")
endif()

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.14.0
)
FetchContent_MakeAvailable(googletest)

add_executable(laba7_oop
    src/main.cpp
    src/npc.cpp
    src/dragon.cpp
    src/frog.cpp
    src/knight.cpp
    src/fight_visitor.cpp
    src/observer.cpp
    src/npc_factory.cpp
    src/fight_manager.cpp
)

add_executable(laba7_tests
    tests/test_main.cpp
    tests/test_npc.cpp
    tests/test_factory.cpp
    tests/test_visitor.cpp
    src/npc.cpp
    src/dragon.cpp
    src/frog.cpp
    src/knight.cpp
    src/fight_visitor.cpp
    src/observer.cpp
    src/npc_factory.cpp
    src/fight_manager.cpp
)

target_include_directories(laba7_oop PRIVATE include)
target_include_directories(laba7_tests PRIVATE include)

target_link_libraries(laba7_tests PRIVATE gtest_main pthread)

enable_testing()
add_test(NAME Lab7Tests COMMAND laba7_tests)

set_target_properties(laba7_oop laba7_tests PROPERTIES 
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

if(WIN32)
    target_link_libraries(laba7_oop PRIVATE pthread)
endif()