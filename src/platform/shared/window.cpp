#include "ioilib/window.hpp"
#include "ioilib/renderer.hpp"
#include "ioilib/shader.hpp"
#include "ioilib/utils/print.hpp"
#include "window.hpp"
#include <cstdlib>

#include <algorithm>

#ifdef IOILIB_USE_WGPU
#include "../../renderer/wgpu/wgpu.hpp"
#else
#include "../../renderer/opengl/opengl.hpp"
#endif
#ifndef IOILIB_WEB
#include "../../renderer/vulkan/vulkan.hpp"
#endif

WindowBuilder WindowBuilder::init() { return WindowBuilder(); }

WindowBuilder &WindowBuilder::vsync_hint() {
  this->mFlags.vsyncHint = 1;
  return *this;
};
WindowBuilder &WindowBuilder::fullscreen_mode() {
  this->mFlags.fullscreenMode = 1;
  return *this;
};
WindowBuilder &WindowBuilder::resizable() {
  this->mFlags.windowResizable = 1;
  return *this;
};
WindowBuilder &WindowBuilder::undecorated() {
  this->mFlags.windowUndecorated = 1;
  return *this;
};

WindowBuilder &WindowBuilder::hidden() {
  this->mFlags.windowHidden = 1;
  return *this;
};
WindowBuilder &WindowBuilder::minimized() {
  this->mFlags.windowMinimized = 1;
  return *this;
};
WindowBuilder &WindowBuilder::unfocused() {
  this->mFlags.windowUnfocused = 1;
  return *this;
};
WindowBuilder &WindowBuilder::topmost() {
  this->mFlags.windowTopmost = 1;
  return *this;
};
WindowBuilder &WindowBuilder::transparent() {
  this->mFlags.windowTransparent = 1;
  return *this;
};

WindowBuilder &WindowBuilder::width(int width) {
  this->mWidth = width;
  return *this;
};

WindowBuilder &WindowBuilder::height(int height) {
  this->mHeight = height;
  return *this;
};

#if !defined(IOILIB_USE_WGPU)
Renderer *WindowWithGL::get_renderer(size_t gpu_idx, Renderer::Type ty) {
  bool avail = true;
  GLRenderer *grenderer;
  const char *_backend;
  grenderer = new GLRenderer(this, &avail);
  if (!avail) {
    println("fail.");
    if (_backend || ty != Renderer::Type::Auto) {
      panic("Requested OpenGL backend but it is unsupported with with your "
            "configuration.");
    }
    return nullptr;
  } else {
    println("chosen.");
    grenderer->set_shader(grenderer->default_shader());
    return grenderer;
  }
}
#else
Renderer *WindowWithGL::get_renderer(size_t gpu_idx, Renderer::Type ty) {
  return nullptr;
}
#endif

#ifndef IOILIB_WEB
Renderer *WindowWithVulkanAndGL::get_renderer(size_t idx, Renderer::Type ty) {
#if defined(IOILIB_USE_WGPU)
  return new WGPURenderer(mWidth, mHeight);
#else
  bool avail = true;
  GLRenderer *grenderer;
#ifndef IOILIB_WEB
  VulkanRenderer *vrenderer;
#endif
  bool tried_vk = false, tried_gl = false;
  const char *_backend;
  println("Selecting ioilib backend...");

  switch (ty) {
  case Renderer::Type::Auto:
    break;
  case Renderer::Type::Vulkan:
    goto try_vk;
    break;
  case Renderer::Type::OpenGL:
    goto try_gl;
    break;
  }
  if ((_backend = getenv("IOILIB_BACKEND"))) {
    std::string backend = _backend;
    /* convert it to lower case */
    std::transform(backend.begin(), backend.end(), backend.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    println("IOILIB_BACKEND={}", backend.c_str());
    if (backend == "opengl") {
      goto try_gl;
    }
    if (backend == "vulkan") {
      goto try_vk;
    }
    panic("[WARNING] Invalid IOILIB_BACKEND value \"{}\" given. Options are "
          "'vulkan' and 'opengl'");
  } else {
    if (!this->has_vulkan()) {
      println("Definitely cannot use Vulkan, trying OpenGL...");
      goto try_gl;
    }
    if (this->prefer_gl()) {
      println("Platform prefers OpenGL for this window, trying it first...");
      goto try_gl;
    }
  try_vk:
#ifndef IOILIB_WEB
    print("Trying Vulkan...");
    vrenderer = new VulkanRenderer(this);
    vrenderer->init(0, &avail);
    if (!avail) {
      println("fail.");
      if (_backend || ty != Renderer::Type::Auto) {
        panic(
            "Requested Vulkan backend but it is unavaliable on this machine.");
      }
    } else {
      println("chosen.");
      vrenderer->set_shader(vrenderer->default_shader());
      return vrenderer;
    }
#endif
  try_gl:
    print("Trying OpenGL...");
    grenderer =
        reinterpret_cast<GLRenderer *>(WindowWithGL::get_renderer(idx, ty));
    if (grenderer) {
      return grenderer;
    }
  }
  panic("Could not create window. Your computer doesn't support Vulkan and "
        "something prevents us from "
        "setting up OpenGL. Check to make sure you have the right drivers "
        "installed.");
#endif
};
#endif
