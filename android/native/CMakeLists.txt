cmake_minimum_required(VERSION 3.10)

# Project name
project(low_light_enhancer)

# Enable C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Android-specific flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -ffast-math")
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -Wl,--no-undefined")

# --------------------------------------------------
# Native library
# --------------------------------------------------
add_library(
        low_light_enhancer
        SHARED
        enhancer.cpp
        utils/frame_utils.cpp
)

# --------------------------------------------------
# Include directories
# --------------------------------------------------
target_include_directories(
        low_light_enhancer
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/utils
)

# --------------------------------------------------
# Android system libraries
# --------------------------------------------------
find_library(log-lib log)
find_library(android-lib android)

target_link_libraries(
        low_light_enhancer
        ${log-lib}
        ${android-lib}
)

# --------------------------------------------------
# Optional: OpenCV support (commented by default)
# --------------------------------------------------
# set(OpenCV_DIR ${CMAKE_SOURCE_DIR}/opencv/sdk/native/jni)
# find_package(OpenCV REQUIRED)
# target_link_libraries(low_light_enhancer ${OpenCV_LIBS})

# --------------------------------------------------
# Optional: ONNX Runtime Mobile (commented by default)
# --------------------------------------------------
# add_library(onnxruntime SHARED IMPORTED)
# set_target_properties(
#     onnxruntime PROPERTIES
#     IMPORTED_LOCATION
#     ${CMAKE_SOURCE_DIR}/onnxruntime/lib/libonnxruntime.so
# )
# target_include_directories(
#     low_light_enhancer
#     PRIVATE
#     ${CMAKE_SOURCE_DIR}/onnxruntime/include
# )
# target_link_libraries(low_light_enhancer onnxruntime)

# --------------------------------------------------
# NEON optimizations (ARM only)
# --------------------------------------------------
if(ANDROID_ABI MATCHES "armeabi-v7a|arm64-v8a")
    target_compile_options(low_light_enhancer PRIVATE -mfpu=neon)
endif()
