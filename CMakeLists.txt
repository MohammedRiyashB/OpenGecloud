cmake_minimum_required(VERSION 3.16)
project(OpenGecloud VERSION 0.1.0 LANGUAGES CXX)

option(OPENGECLOUD_BUILD_TESTS "Build host-side unit tests" ON)

add_library(opengecloud_core
    src/core/session_controller.cpp
    src/input/input_router.cpp
    src/provider/gfn/gfn_provider_unavailable.cpp
    src/provider/gfn/gfn_deep_link.cpp
)
target_include_directories(opengecloud_core PUBLIC include)
target_compile_features(opengecloud_core PUBLIC cxx_std_17)

if(MSVC)
    target_compile_options(opengecloud_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(opengecloud_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(EMSCRIPTEN)
    add_executable(opengecloud_wasm src/platform/tizen/wasm_entry.cpp)
    target_link_libraries(opengecloud_wasm PRIVATE opengecloud_core)
    target_link_options(opengecloud_wasm PRIVATE
        "-sMODULARIZE=1"
        "-sEXPORT_NAME=OpenGecloudWasm"
        "-sENVIRONMENT=web"
        "-sALLOW_MEMORY_GROWTH=1"
        "-sEXPORTED_FUNCTIONS=['_main','_ocg_session_state','_ocg_provider_ready']"
    )
endif()

if(OPENGECLOUD_BUILD_TESTS AND NOT EMSCRIPTEN)
    enable_testing()

    add_executable(opengecloud_session_tests tests/session_controller_test.cpp)
    target_link_libraries(opengecloud_session_tests PRIVATE opengecloud_core)
    add_test(NAME opengecloud_session_tests COMMAND opengecloud_session_tests)

    add_executable(opengecloud_input_tests tests/input_router_test.cpp)
    target_link_libraries(opengecloud_input_tests PRIVATE opengecloud_core)
    add_test(NAME opengecloud_input_tests COMMAND opengecloud_input_tests)

    add_executable(opengecloud_gfn_deep_link_tests tests/gfn_deep_link_test.cpp)
    target_link_libraries(opengecloud_gfn_deep_link_tests PRIVATE opengecloud_core)
    add_test(NAME opengecloud_gfn_deep_link_tests COMMAND opengecloud_gfn_deep_link_tests)
endif()
