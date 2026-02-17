#include "../../../shared/window.hpp"
#include "../xkb.h"
#include "ioilib/types.hpp"
#include "ioilib/utils/print.hpp"
#include <cstdint>
#include <ioilib/window.hpp>
#include <optional>
#include <vector>
#include <vulkan/vulkan_core.h>
#include <xkbcommon/xkbcommon.h>

extern "C" {
typedef struct drm_window_rs_t drm_window_rs;
drm_window_rs *new_drm_window(const char *card, void *window);
void drop_drm_window(drm_window_rs *);
typedef struct dispatch_table_t {
  void (*prepare)(drm_window_rs *);
  void (*finish)(drm_window_rs *);
  int32_t (*drm_fd)(drm_window_rs *);
  uint32_t (*connector_id)(drm_window_rs *);
  uint32_t (*plane_index)(drm_window_rs *);
  uint32_t (*width)(drm_window_rs *);
  uint32_t (*height)(drm_window_rs *);
  bool (*should_close)(drm_window_rs *);
  bool (*is_fullscreen)(drm_window_rs *);
  void (*toggle_fullscreen)(drm_window_rs *);
  void (*get_mouse_position)(drm_window_rs *, float *x, float *y);
  void (*get_mouse_delta)(drm_window_rs *, float *x, float *y);
  void (*get_mouse_wheel_move)(drm_window_rs *, float *x, float *y);
} dispatch_table;
dispatch_table drm_window_dp_table();
}

class DRMWindow : public DesktopPlatform {
  dispatch_table mDispatchTable;
  WindowFlags mFlags;

  drm_window_rs *mDRMWindowRS = nullptr;

  VkDisplayKHR mDRMDisplay = nullptr;
  VkDisplayModeKHR mDRMDisplayMode = nullptr;

  vkInstanceHolder mVkInstanceHolder = nullptr;
  VkSurfaceKHR mVKSurface = nullptr;

  PFN_vkGetDrmDisplayEXT mVkGetDrmDisplayEXT = nullptr;

  DRMWindow(std::string title, WindowFlags flags, int width, int height)
      : mFlags(flags), mDispatchTable(drm_window_dp_table()) {
    // in Debug mode, we want to request validation layers.
#ifdef IOILIB_DEBUG
#define ENABLE_VALIDATION true
#else
#define ENABLE_VALIDATION false
#endif

    println("debug build: {}", ENABLE_VALIDATION ? "true" : "false");
#ifdef IOILIB_DEBUG
    mVkInstanceHolder = new_instance_holder(nullptr, true);
#else
    mVkInstanceHolder = new_instance_holder(nullptr, false);
#endif
    if (has_xkb()) {
      mXKBContext = xkb_context_new(XKB_CONTEXT_NO_FLAGS);
      mXKBKeymap = xkb_keymap_new_from_names(mXKBContext, nullptr,
                                             XKB_KEYMAP_COMPILE_NO_FLAGS);
      mXKBState = xkb_state_new(mXKBKeymap);
    }
  }

public:
  struct xkb_context *mXKBContext = nullptr;
  struct xkb_keymap *mXKBKeymap = nullptr;
  struct xkb_state *mXKBState = nullptr;

  static std::optional<DRMWindow *> init(std::string title, WindowFlags flags,
                                         int width, int height) {
    auto d = new DRMWindow(title, flags, width, height);

    d->mVkGetDrmDisplayEXT = (PFN_vkGetDrmDisplayEXT)vkGetInstanceProcAddr(
        d->vk_instance(), "vkGetDrmDisplayEXT");
    if (!d->mVkGetDrmDisplayEXT) {
      println("vkGetDrmDisplayEXT not found");
      delete d;
      return {};
    } else {
      return d;
    }
  }
  ~DRMWindow() { drop_drm_window(mDRMWindowRS); };
  DRMWindow(const DRMWindow &) = delete;
  DRMWindow &operator=(const DRMWindow &) = delete;

  Renderer *get_renderer(size_t idx) override;

  vkInstanceHolder vk_instance_holder() override { return mVkInstanceHolder; };
  VkInstance vk_instance() override {
    return instance_holder_get_instance(this->mVkInstanceHolder);
  };
  VkSurfaceKHR vk_surface() override { return mVKSurface; };

  void prepare() override { mDispatchTable.prepare(mDRMWindowRS); };
  void finish() override { mDispatchTable.finish(mDRMWindowRS); };
  int width() override { return mDispatchTable.width(mDRMWindowRS); };
  int height() override { return mDispatchTable.height(mDRMWindowRS); };
  bool should_close() override {
    return mDispatchTable.should_close(mDRMWindowRS);
  };
  bool is_fullscreen() override {
    return mDispatchTable.is_fullscreen(mDRMWindowRS);
  };
  void toggle_fullscreen() override {
    return mDispatchTable.toggle_fullscreen(mDRMWindowRS);
  };
  Vec2 get_mouse_position() override {
    float x, y;
    mDispatchTable.get_mouse_position(mDRMWindowRS, &x, &y);
    return Vec2(x, y);
  };
  Vec2 get_mouse_delta() override {
    float x, y;
    mDispatchTable.get_mouse_delta(mDRMWindowRS, &x, &y);
    return Vec2(x, y);
  };
  Vec2 get_mouse_wheel_move() override {
    float x, y;
    mDispatchTable.get_mouse_wheel_move(mDRMWindowRS, &x, &y);
    return Vec2(x, y);
  };

  WindowFlags flags() override { return mFlags; };
  void set_flags(WindowFlags flags) override { mFlags = flags; };

  bool is_hidden() override { return false; };
  bool is_minimized() override { return false; };
  bool is_maximized() override { return true; };
  bool is_focused() override { return true; };
  void toggle_borderless_windowed() override {};
  void maximize() override {};
  void minimize() override {};
  void restore() override {};
  void set_window_icon(Image image) override {};
  void set_window_title(std::string title) override {};
  void set_window_min_size(int width, int height) override {};
  void set_window_max_size(int width, int height) override {};
  void set_window_size(int width, int height) override {};
  Vec2 position() override { return Vec2(0, 0); };
  void set_position(Vec2 pos) override {};
  std::vector<uint8_t> get_clipboard_contents() override {
    return std::vector<uint8_t>();
  };
  std::string get_key_name(KeyboardKey key) override { return ""; };
  void set_mouse_cursor(MouseCursor cursor) override {};

  void take_screenshot(std::string fileName) override {};
  void open_url(std::string url) override {};
};
