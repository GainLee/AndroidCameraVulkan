/*
 * Copyright (c) 2022 Gain
 * SPDX-License-Identifier: LicenseRef-MITNC-1.0
 */

#include "Processor.h"
#include "../util/LogUtil.h"
#include "Engine_CameraHwb.h"
#include "includes/cube_data.h"
#include "jni.h"
#include <VulkanContext.h>
#include <stdexcept>
#include <vector>
#include <vulkan/vulkan.hpp>

#include <chrono>
#include <thread>

std::unique_ptr<Processor> Processor::create(AAssetManager *assetManager) {
  auto sample = std::make_unique<Processor>();
  sample->initialize(assetManager);
  return std::move(sample);
}

Processor::Processor() {}

void Processor::configEngine(uint32_t type) {
  switch (type) {
  case EngineType::CAMERA_HARDWAREBUFFER: {
    mEngineContext = std::make_unique<Engine_CameraHwb>(mVulkanContext);
    break;
  }
  case EngineType::HWB_TO_NV21: {
    //			mEngineContext =
    //std::make_unique<Engine_HwbToNV21>(mVulkanContext);
    break;
  }
  }
}

void Processor::initialize(AAssetManager *assetManager) {
  mVulkanContext = std::make_shared<VulkanContext>();

  const bool success = mVulkanContext->create(assetManager);
  assert(success);
}

void Processor::setWindow(ANativeWindow *window, uint32_t w, uint32_t h) {
  // init swapchain
  mEngineContext->connectSwapChain();
  mEngineContext->setNativeWindow(window, w, h);
}

void Processor::onWindowSizeChanged(ANativeWindow *window, uint32_t w,
                                    uint32_t h) {
  // Recreate swap chain
  mEngineContext->setNativeWindow(window, w, h);
  mEngineContext->windowResize();
}

void Processor::prepareHardwareBuffer(JNIEnv *env, AHardwareBuffer *buffer,
                                      int orientation) {
  Engine_CameraHwb *context =
      dynamic_cast<Engine_CameraHwb *>(mEngineContext.get());
  context->setHdwImage(buffer, orientation);

  mEngineContext->prepare(env);
}

void Processor::getNV21FromHardwareBuffer(JNIEnv *env, AHardwareBuffer *buffer,
                                          void *outputData) {
  //	Engine_HwbToNV21 *context = dynamic_cast<Engine_HwbToNV21
  //*>(mEngineContext.get()); 	context->getNV21FromHardwareBuffer(buffer,
  //outputData);
}

void Processor::render(bool loop) {
  mLoopDraw = loop;
  do {
    mEngineContext->draw();
  } while (mLoopDraw);
}

void Processor::stopLoopRender() { mLoopDraw = false; }

void Processor::unInit(JNIEnv *env) {}