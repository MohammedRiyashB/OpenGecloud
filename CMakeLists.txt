cmake_minimum_required(VERSION 3.16)
project(OpenGecloud VERSION 0.1.0 LANGUAGES CXX)

option(OPENGECLOUD_BUILD_TESTS "Build host-side unit tests" ON)

add_library(opengecloud_core
    src/core/session_controller.cpp
    src/provider/gfn/gfn_provider_unavailable.cpp
)
target_include_directories(opengecloud_core PUBLIC include)
target_compile_features(opengecloud_core PUBLIC cxx_std_17)

if(MSVC)
    target_compile_options(opengecloud_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(opengecloud_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(OPENGECLOUD_BUILD_TESTS)
    enable_testing()
    add_executable(opengecloud_session_tests tests/session_controller_test.cpp)
    target_link_libraries(opengecloud_session_tests PRIVATE opengecloud_core)
    add_test(NAME opengecloud_session_tests COMMAND opengecloud_session_tests)
endif()
