#pragma once
#include "../shared/window.hpp"
#include <ioilib/window.hpp>

#include <AppKit/AppKit.h>
#include <AppKit/NSWindow.h>
#include <Appkit/NSApplication.h>
#include <Foundation/Foundation.h>

#include <Cocoa/Cocoa.h>
#include <mach/clock.h>
#include <mach/mach.h>

#define VK_USE_PLATFORM_METAL_EXT
#include "../../renderer/vulkan/vulkan.hpp"
#include "../../renderer/vulkan/vulkan_functions.h"

@interface ioilibView : NSView {
}
@end

class CocoaWindow : public DesktopPlatform {
  WindowFlags mFlags;
  vkInstanceHolder mVkInstanceHolder;

  NSApplication *application;
  NSWindow *window;
  NSModalSession modal_session;
  ioilibView *view;

  VkSurfaceKHR mVKSurface;

  CVDisplayLinkRef mDisplayLink;

public:
  CocoaWindow(std::string title, WindowFlags flags, int width, int height);
  ~CocoaWindow() override;
  CocoaWindow(const CocoaWindow &) = delete;
  CocoaWindow &operator=(const CocoaWindow &) = delete;
  void prepare() override;
  void finish() override;
  int width() override;
  int height() override;
  WindowFlags flags() override { return this->mFlags; };
  void set_flags(WindowFlags flags) override { this->mFlags = flags; };
  bool should_close() override;
  bool is_fullscreen() override;
  bool is_hidden() override;
  bool is_minimized() override;
  bool is_maximized() override;
  void toggle_fullscreen() override;
  void toggle_borderless_windowed() override;
  void maximize() override;
  void minimize() override;
  void restore() override;
  void set_window_icon(Image image) override;
  void set_window_title(std::string title) override;
  void set_window_min_size(int width, int height) override;
  void set_window_max_size(int width, int height) override;
  void set_window_size(int width, int height) override;
  Vec2 get_mouse_position() override;
  Vec2 get_mouse_delta() override;
  Vec2 get_mouse_wheel_move() override;
  void set_mouse_cursor(MouseCursor cursor) override;

  Vec2 position() override;
  void set_position(Vec2 v) override;

  void take_screenshot(std::string fileName) override;
  void open_url(std::string url) override;

  vkInstanceHolder vk_instance_holder() override { return mVkInstanceHolder; };
  VkInstance vk_instance() override;
  VkSurfaceKHR vk_surface() override;

  static CVReturn output_callback(CVDisplayLinkRef displayLink,
                                  const CVTimeStamp *inNow,
                                  const CVTimeStamp *inOutputTime,
                                  CVOptionFlags flagsIn,
                                  CVOptionFlags *flagsOut,
                                  void *CV_NULLABLE displayLinkContext);

  Window::Backend backend() override { return Window::Backend::Cocoa; }
};
