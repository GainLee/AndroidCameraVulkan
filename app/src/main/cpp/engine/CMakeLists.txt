# Copyright (c) 2022 Gain
# SPDX-License-Identifier: LicenseRef-MITNC-1.0

include_directories(
        util
        external
)

file(GLOB src-files
        ${ENGINE_DIR}/*.cpp
        ${ENGINE_DIR}/external/*.cpp)

add_library(vkEngine SHARED ${src-files})

find_library(liblog log)
find_library(libandroid android)
find_library(libjnigraphics jnigraphics)

# Specifies libraries CMake should link to your target library. You
# can link multiple libraries, such as libraries you define in this
# build script, prebuilt third-party libraries, or system libraries.

target_link_libraries( # Specifies the target library.
        vkEngine
        # Links the target library to the log library
        # included in the NDK.
        ${liblog}
        ${libandroid}
        ${libjnigraphics}
        )