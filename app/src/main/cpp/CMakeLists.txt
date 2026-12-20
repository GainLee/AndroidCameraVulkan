# Copyright (c) 2022 Gain
# SPDX-License-Identifier: LicenseRef-MITNC-1.0

cmake_minimum_required(VERSION 3.10.2)

project("vulkanSample")

set(ENGINE_DIR ${CMAKE_SOURCE_DIR}/engine)

include_directories(
        processors
        processors/includes
        engine
        engine/util
        engine/external
)

file(GLOB src-files
        ${CMAKE_SOURCE_DIR}/*.cpp
        ${CMAKE_SOURCE_DIR}/processors/*.cpp)

add_subdirectory(engine)

find_library(liblog log)
find_library(libandroid android)
find_library(libjnigraphics jnigraphics)

add_library(vulkanSample SHARED ${src-files})

target_compile_definitions(${PROJECT_NAME} PUBLIC VULKAN_HPP_DISPATCH_LOADER_DYNAMIC=1)

target_link_libraries(vulkanSample
        vkEngine
        ${liblog}
        ${libandroid}
        ${libjnigraphics}
        )