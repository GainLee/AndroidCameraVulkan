/*
 * Copyright (c) 2022 Gain
 * SPDX-License-Identifier: LicenseRef-MITNC-1.0
 */

#include "engine/util/LogUtil.h"
#include "jni.h"
#include "processors/Processor.h"
#include <android/native_window_jni.h>
#include <stdexcept>

#define JCMCPRV(rettype, name)                                                 \
  extern "C" JNIEXPORT rettype JNICALL                                         \
      Java_com_gain_android_1camera_1vulkan_NativeVulkan_##name

Processor *castToProcessor(jlong handle) {
  return reinterpret_cast<Processor *>(static_cast<uintptr_t>(handle));
}

JCMCPRV(jlong, nativeInit)
(JNIEnv *env, jobject thiz, jobject asset_manager) {
  auto *assetManager = AAssetManager_fromJava(env, asset_manager);
  assert(assetManager != nullptr);
  auto sample = Processor::create(assetManager);
  return static_cast<jlong>(reinterpret_cast<uintptr_t>(sample.release()));
}

JCMCPRV(void, nativeUnInit)
(JNIEnv *env, jobject thiz, jlong handle) {
  if (handle == 0L) {
    return;
  }
  auto sample = castToProcessor(handle);
  sample->unInit(env);
  delete sample;
}

JCMCPRV(void, nativeConfigEngine)
(JNIEnv *env, jobject thiz, jlong handle, jint type) {
  castToProcessor(handle)->configEngine(type);
}

JCMCPRV(void, nativeStartRender)
(JNIEnv *env, jobject thiz, jlong handle, jboolean loop) {
  castToProcessor(handle)->render(loop);
}

JCMCPRV(void, nativeSetWindow)
(JNIEnv *env, jobject thiz, jlong handle, jobject surface, jint width,
 jint height) {
  ANativeWindow *window = ANativeWindow_fromSurface(env, surface);
  castToProcessor(handle)->setWindow(window, width, height);
}

JCMCPRV(void, nativeStopLoopRender)
(JNIEnv *env, jobject thiz, jlong handle) {
  castToProcessor(handle)->stopLoopRender();
}

JCMCPRV(void, nativePrepareHardwareBuffer)
(JNIEnv *env, jobject thiz, jlong handle, jobject buffer, jint orientation) {
  AHardwareBuffer *nativeBuffer =
      AHardwareBuffer_fromHardwareBuffer(env, buffer);
  if (!nativeBuffer) {
    __android_log_print(ANDROID_LOG_INFO, "Vulkan",
                        "Unable to obtain native HardwareBuffer.");
    return;
  }

  castToProcessor(handle)->prepareHardwareBuffer(env, nativeBuffer,
                                                 orientation);
}

JCMCPRV(void, nativeOnWindowSizeChanged)
(JNIEnv *env, jobject thiz, jlong handle, jobject surface, jint width,
 jint height) {
  ANativeWindow *window = ANativeWindow_fromSurface(env, surface);
  castToProcessor(handle)->onWindowSizeChanged(window, width, height);
}