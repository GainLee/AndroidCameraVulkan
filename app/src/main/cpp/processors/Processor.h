/*
 * Copyright (c) 2022 Gain
 * SPDX-License-Identifier: LicenseRef-MITNC-1.0
 */

#ifndef GAINVULKANSAMPLE_SAMPLE_H
#define GAINVULKANSAMPLE_SAMPLE_H

#include "../engine/VulkanContext.h"
#include "../engine/VulkanImageWrapper.h"
#include "EngineContext.h"
#include <android/native_window_jni.h>
#include <glm/vec2.hpp>
#include <memory>
#include <vulkan/vulkan.hpp>

using namespace gain;

// 与NativeVulkan.java中EngineType保持一致
enum EngineType { CAMERA_HARDWAREBUFFER, HWB_TO_NV21, LUT };

class Processor {
public:
  explicit Processor();

  static std::unique_ptr<Processor> create(AAssetManager *assetManager);

  void configEngine(uint32_t type);

  void initialize(AAssetManager *assetManager);

  void unInit(JNIEnv *env);

  void prepareHardwareBuffer(JNIEnv *env, AHardwareBuffer *buffer,
                             int orientation);

  void getNV21FromHardwareBuffer(JNIEnv *env, AHardwareBuffer *buffer,
                                 void *outputData);

  void render(bool loop);

  void stopLoopRender();

  void setWindow(ANativeWindow *window, uint32_t w, uint32_t h);

  void onWindowSizeChanged(ANativeWindow *window, uint32_t w, uint32_t h);

private:
  std::shared_ptr<VulkanContext> mVulkanContext;

  std::unique_ptr<EngineContext> mEngineContext;

  bool mLoopDraw;
};

#endif // GAINVULKANSAMPLE_SAMPLE_H
