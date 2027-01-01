cmake_minimum_required(VERSION 3.27)
project(OpenGecloudGfnRuntimeProbe LANGUAGES C)

if(NOT CMAKE_SYSTEM_NAME STREQUAL "Linux" OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR
        "The NVIDIA GeForce NOW Runtime SDK probe is only configured for Linux x64. "
        "It is not a Tizen/WASM client target."
    )
endif()

set(GFN_SDK_ROOT "" CACHE PATH "Path to an NVIDIA GeForceNOW-SDK 5.0 distribution")
if(NOT GFN_SDK_ROOT)
    message(FATAL_ERROR
        "Set GFN_SDK_ROOT to your separately downloaded NVIDIA SDK directory. "
        "Do not copy licensed SDK files into OpenGecloud."
    )
endif()

set(GFN_SDK_INCLUDE_DIR "${GFN_SDK_ROOT}/include")
set(GFN_SDK_WRAPPER_C "${GFN_SDK_INCLUDE_DIR}/GfnRuntimeSdk_Wrapper.c")

if(NOT EXISTS "${GFN_SDK_INCLUDE_DIR}/GfnRuntimeSdk_Wrapper.h" OR
   NOT EXISTS "${GFN_SDK_INCLUDE_DIR}/GfnRuntimeSdk_CAPI.h" OR
   NOT EXISTS "${GFN_SDK_WRAPPER_C}")
    message(FATAL_ERROR
        "GFN_SDK_ROOT does not contain the expected include/GfnRuntimeSdk_Wrapper.* files."
    )
endif()

add_library(opengcloud_gfn_sdk_wrapper STATIC "${GFN_SDK_WRAPPER_C}")
target_include_directories(opengcloud_gfn_sdk_wrapper PUBLIC "${GFN_SDK_INCLUDE_DIR}")
target_compile_features(opengcloud_gfn_sdk_wrapper PUBLIC c_std_11)
target_link_libraries(opengcloud_gfn_sdk_wrapper PUBLIC "${CMAKE_DL_LIBS}")

add_executable(opengcloud_gfn_runtime_probe main.c)
target_link_libraries(opengcloud_gfn_runtime_probe PRIVATE opengcloud_gfn_sdk_wrapper)
target_compile_features(opengcloud_gfn_runtime_probe PRIVATE c_std_11)
