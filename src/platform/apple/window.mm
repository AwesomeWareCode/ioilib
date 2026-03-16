#include "window.hpp"

#include <vulkan/vulkan_metal.h>
#include <ioilib/utils/print.hpp>
#include <ioilib/utils/panic.hpp>

CocoaWindow::CocoaWindow(std::string title, WindowFlags flags, int width,
                         int height)
    : mFlags(flags) {
  NSRect rect = NSMakeRect(0, 0, width, height);

  this->application = [NSApplication sharedApplication];
  this->window = [[NSWindow alloc]
      initWithContentRect:rect
                styleMask:(NSWindowStyleMaskTitled | NSWindowStyleMaskClosable |
                           NSWindowStyleMaskMiniaturizable |
                           NSWindowStyleMaskResizable)
                  backing:NSBackingStoreBuffered
                    defer:NO];
  [this->window center];
  [this->window makeKeyAndOrderFront:nil];
  [this->application setActivationPolicy:NSApplicationActivationPolicyRegular];
  [this->application activateIgnoringOtherApps:YES];

  // this->modal_session = [this->application beginModalSessionForWindow:this->window];

  // in Debug mode, we want to request validation layers.
#ifdef IOILIB_DEBUG
#define ENABLE_VALIDATION true
#else
#define ENABLE_VALIDATION false
#endif
#ifdef IOILIB_DEBUG
  mVkInstanceHolder = new_instance_holder(nullptr, true);
#else
  mVkInstanceHolder = new_instance_holder(nullptr, false);
#endif
  if (!mVkInstanceHolder) {
  vulkanMissing:
    panic("Vulkan Library not found. The devs may have forgotten to ship "
          "MoltenVK. "
          "Either yell at them, or install the Vulkan SDK onto your computer "
          "to force this to work.");
  }
  auto inst = instance_holder_get_instance(mVkInstanceHolder);
  if (!load_vulkan_functions(inst)) {
    goto vulkanMissing;
  };

  this->view = [[ioilibView alloc] initWithFrame:rect];
  this->view.wantsLayer = true;

  this->window.contentView = this->view;

  VkMetalSurfaceCreateInfoEXT createInfo{
      .sType = VK_STRUCTURE_TYPE_METAL_SURFACE_CREATE_INFO_EXT,
      .pNext = NULL,
      .flags = 0,
      .pLayer = (CAMetalLayer *)this->view.layer,
  };

  PFN_vkCreateMetalSurfaceEXT vkCreateMetalSurfaceEXT =
      (PFN_vkCreateMetalSurfaceEXT)vkGetInstanceProcAddr(
          inst, "vkCreateMetalSurfaceEXT");

  VK_CMD(vkCreateMetalSurfaceEXT(inst, &createInfo, NULL, &mVKSurface));

 //  CVDisplayLinkCreateWithActiveCGDisplays(&mDisplayLink);
	// CVDisplayLinkSetOutputCallback(mDisplayLink, CocoaWindow::output_callback, view.layer);
	// CVDisplayLinkStart(mDisplayLink);
};
CocoaWindow::~CocoaWindow() { [this->window release]; };

void CocoaWindow::prepare() {
    @autoreleasepool {
        NSEvent *ev;
        while ((ev = [NSApp nextEventMatchingMask:NSEventMaskAny
                                        untilDate:[NSDate distantFuture]
                                           inMode:NSDefaultRunLoopMode
                                          dequeue:YES])) {
            [NSApp sendEvent:ev];
        }
        [NSApp updateWindows];
    }
}
void CocoaWindow::finish(){
    // println("Test\n");

};
int CocoaWindow::width() { return this->window.frame.size.width; };
int CocoaWindow::height() { return this->window.frame.size.height; };
bool CocoaWindow::should_close() { return false; };
bool CocoaWindow::is_fullscreen() { return false; };
bool CocoaWindow::is_hidden() { return false; };
bool CocoaWindow::is_minimized() { return false; };
bool CocoaWindow::is_maximized() { return false; };
void CocoaWindow::toggle_fullscreen(){};
void CocoaWindow::toggle_borderless_windowed(){};
void CocoaWindow::maximize(){};
void CocoaWindow::minimize(){};
void CocoaWindow::restore(){};
void CocoaWindow::set_window_icon(Image image){};
void CocoaWindow::set_window_title(std::string title){};
void CocoaWindow::set_window_min_size(int width, int height){};
void CocoaWindow::set_window_max_size(int width, int height){};
void CocoaWindow::set_window_size(int width, int height){};

Vec2 CocoaWindow::position(){return Vec2(0,0);};
void CocoaWindow::set_position(Vec2 v){};
Vec2 CocoaWindow::get_mouse_position() { return Vec2(0, 0); };
Vec2 CocoaWindow::get_mouse_delta() { return Vec2(0, 0); };
Vec2 CocoaWindow::get_mouse_wheel_move() { return Vec2(0, 0); };
void CocoaWindow::set_mouse_cursor(MouseCursor cursor){};

void CocoaWindow::take_screenshot(std::string fileName){};
void CocoaWindow::open_url(std::string url){};

VkInstance CocoaWindow::vk_instance() {
  return instance_holder_get_instance(this->mVkInstanceHolder);
};
VkSurfaceKHR CocoaWindow::vk_surface() { return this->mVKSurface; };

Window *WindowBuilder::build(std::string title) {
  WINDOW_BACKEND = WIN_BACKEND_COCOA;

  CocoaWindow *w = new CocoaWindow(title, mFlags, mWidth, mHeight);
  w->internal_gamepad_setup();
  return w;
}


// CVReturn CocoaWindow::output_callback(
// CVDisplayLinkRef displayLink,
// const CVTimeStamp * inNow,
// const CVTimeStamp * inOutputTime,
// CVOptionFlags flagsIn,
// CVOptionFlags * flagsOut,
// void * CV_NULLABLE displayLinkContext) {

// dispatch_async(dispatch_get_main_queue(), ^{
//     println("oh.\n");

// });

// return kCVReturnSuccess;
// };

@implementation ioilibView

/** Indicates that the view wants to draw using the backing layer instead of
 * using drawRect:.  */
- (BOOL)wantsUpdateLayer {
  return YES;
}

/** Returns a Metal-compatible layer. */
+ (Class)layerClass {
  return [CAMetalLayer class];
}

/** If the wantsLayer property is set to YES, this method will be invoked to
 * return a layer instance. */
- (CALayer *)makeBackingLayer {
  CALayer *layer = [self.class.layerClass layer];
  CGSize viewScale = [self convertSizeToBacking:CGSizeMake(1.0, 1.0)];
  layer.contentsScale = MIN(viewScale.width, viewScale.height);
  return layer;
}

/**
 * If this view moves to a screen that has a different resolution scale (eg.
 * Standard <=> Retina), update the contentsScale of the layer, which will
 * trigger a Vulkan VK_SUBOPTIMAL_KHR result, which causes this demo to replace
 * the swapchain, in order to optimize rendering for the new resolution.
 */
- (BOOL)layer:(CALayer *)layer
    shouldInheritContentsScale:(CGFloat)newScale
                    fromWindow:(NSWindow *)window {
  if (newScale == layer.contentsScale) {
    return NO;
  }

  layer.contentsScale = newScale;
  return YES;
}

@end
