#pragma once

#include "../../../shared/window.hpp"
#include "ioilib/types.hpp"
#include <cstdint>
#include <ioilib/window.hpp>
#include <linux/input-event-codes.h>
#include <string>
#include <xkbcommon/xkbcommon.h>

#include "protocol/cursor-shape-v1.hpp"
#include "protocol/drm-lease-v1.hpp"
#include "protocol/wayland-protocol.hpp"
#include "protocol/xdg-decoration-v1.hpp"
#include "protocol/xdg-shell-client-protocol.hpp"
#include "protocol/xdg-toplevel-v1.hpp"
#include "protocol/xx-zones-v1.hpp"

#include <EGL/egl.h>

class WaylandOutput {
private:
  struct wl_output *mOutput;

public:
  WaylandOutput(struct wl_output *output);
  ~WaylandOutput();
  struct wl_output *wl_output() { return mOutput; };

  // Whether this is the output the window belongs to/
  bool current;

  // output width
  int32_t width;

  // output height
  int32_t height;

  // x position within the global compositor space
  int32_t x;
  // y position within the global compositor space
  int32_t y;
  // width in millimeters of the output
  int32_t physical_width;
  // height in millimeters of the output
  int32_t physical_height;
  // subpixel orientation of the output
  int32_t subpixel;
  // textual description of the manufacturer
  std::string make;
  // textual description of the model
  std::string model;
  // additional transformation applied to buffer contents during presentation
  std::string transform;
};

class WaylandWindow : public DesktopPlatform {

  static bool mAlreadyInitialized;

  void *mWaylandLib = nullptr;

  WindowFlags mFlags;
  int mWidth = 640;
  int mHeight = 480;
  int mLastKnownWidth = 0, mLastKnownHeight = 0;

  struct wl_registry *mRegistry = nullptr;
  struct wl_display *mDisplay = nullptr;

  struct wl_seat *mSeat = nullptr;
  struct wl_compositor *mCompositor = nullptr;
  struct wl_surface *mSurface = nullptr;
  std::vector<WaylandOutput *> mOutputs;

  struct wl_shm *mShm = nullptr;
  struct wl_shm_pool *mShmPool = nullptr;
  std::vector<uint32_t> mShmFormats;

  struct wl_pointer *mPointer = nullptr;
  struct wl_keyboard *mKeyboard = nullptr;

  struct xdg_surface *mXDGSurface = nullptr;
  struct xdg_toplevel *mXDGTopLevel = nullptr;
  struct xdg_wm_base *mXDGWMBase = nullptr;

  struct zxdg_decoration_manager_v1 *mDecorationManager = nullptr;
  struct zxdg_toplevel_decoration_v1 *mToplevelDecoration = nullptr;

  struct xx_zone_manager_v1 *mZoneManager = nullptr;
  struct xx_zone_v1 *mZone = nullptr;
  struct xx_zone_item_v1 *mZoneItem = nullptr;
  Vec2 mZonePosition = Vec2(0, 0);
  Vec2 mZoneWidth = Vec2(0, 0);
  bool mZoneSetup = false;

  bool mDRMAvaliable = false;
  struct wp_drm_lease_v1 *mDRMLease = nullptr;
  struct wp_drm_lease_device_v1 *mDRMLeaseDevice = nullptr;
  struct wp_drm_lease_request_v1 *mDRMLeaseRequest = nullptr;
  struct wp_drm_lease_connector_v1 *mDRMLeaseConnector = nullptr;
  uint32_t mDRMDeviceFD = -1;
  uint32_t mDRMConnectorID = -1;

  struct xdg_toplevel_icon_manager_v1 *mIconManager = nullptr;
  struct xdg_toplevel_icon_v1 *mIcon = nullptr;
  struct wl_buffer *mIconBuffer;
  int mIconFD = -1;

  struct wp_cursor_shape_manager_v1 *mCursorShape = nullptr;

  struct xkb_context *mXKBContext = nullptr;
  struct xkb_keymap *mXKBKeymap = nullptr;
  struct xkb_state *mXKBState = nullptr;

  Vec2 mMousePosition = Vec2(0, 0);
  Vec2 mMouseDelta = Vec2(0, 0);
  Vec2 mMouseWheelMove = Vec2(0, 0);

  int mMouseEnterSerial = 0;

  vkInstanceHolder mVkInstanceHolder;
  VkSurfaceKHR mVKSurface;

  struct xx_zone_item_v1_listener mZoneListener = {
      .frame_extents = zones_frame_extents,
      .position = zones_position,
      .position_failed = zones_position_failed,
      .closed = zones_closed,
  };

  struct wl_registry_listener mRegistryListener = {
      .global = handle_global, .global_remove = handle_global_remove};

  struct wl_output_listener mOutputListener = {
      .geometry = output_geometry,
      .mode = output_mode,
  };
  struct wl_surface_listener mSurfaceListener = {
      .enter = surface_enter,
      .leave = surface_leave,
  };

  struct wl_seat_listener mSeatListener = (wl_seat_listener){
      .capabilities = seat_handle_capabilities, .name = seat_name};
  struct wl_pointer_listener mPointerListener = {
      .enter = pointer_enter,
      .leave = pointer_leave,
      .motion = pointer_motion,
      .button = pointer_button,
      .axis = pointer_axis,
  };
  struct wl_keyboard_listener mKeyboardListener = {
      .keymap = keyboard_handle_keymap,
      .enter = keyboard_handle_enter,
      .leave = keyboard_handle_leave,
      .key = keyboard_handle_key,
      .modifiers = keyboard_handle_modifiers,
      .repeat_info = keyboard_handle_repeat_info,
  };

  struct xdg_surface_listener mXDGSurfaceListener = {
      .configure = xdg_surface_handle_configure};
  struct xdg_toplevel_listener mXDGToplevelListener = {
      .configure = xdg_toplevel_configure, .close = xdg_toplevel_handle_close};
  struct xdg_wm_base_listener mXDGWMBaseListener = {
      .ping = xdg_wm_base_handle_ping};

  struct zxdg_toplevel_decoration_v1_listener mDecorationListener = {
      .configure = decoration_configure,
  };

  struct wp_drm_lease_device_v1_listener mDRMLeaseListener = {
      .drm_fd = drm_device_drm_fd,
      .connector = drm_device_connector,
      .done = drm_device_done,
      .released = drm_device_released,
  };
  struct wp_drm_lease_connector_v1_listener mDRMListener = {
      .name = drm_name,
      .description = drm_description,
      .connector_id = drm_connector_id,
      .done = drm_done,
      .withdrawn = drm_withdrawn,
  };

  EGLNativeWindowType mEGLWindowNative;
  EGLDisplay mEGLDisplay;
  EGLContext mEGLContext;
  EGLSurface mEGLSurface;
  EGLConfig mEGLConfig;

  void *mGLLib;
  void *mWaylandGLLib;
  EGLBoolean (*m_eglGetConfigs)(EGLDisplay display, EGLConfig *configs,
                                EGLint config_size, EGLint *num_config);
  EGLBoolean (*m_eglInitialize)(EGLDisplay display, EGLint *major,
                                EGLint *minor);
  EGLContext (*m_eglCreateContext)(EGLDisplay display, EGLConfig config,
                                   EGLContext share_context,
                                   EGLint const *attrib_list);
  EGLBoolean (*m_eglMakeCurrent)(EGLDisplay display, EGLSurface draw,
                                 EGLSurface read, EGLContext context);
  void *(*m_eglGetProcAddress)(char const *procname);
  EGLBoolean (*m_eglSwapBuffers)(EGLDisplay display, EGLSurface surface);
  EGLBoolean (*m_eglSwapInterval)(EGLDisplay display, EGLint interval);
  EGLint (*m_eglGetError)(void);
  EGLBoolean (*m_eglBindAPI)(EGLenum api);
  EGLDisplay (*m_eglGetDisplay)(NativeDisplayType native_display);
  EGLSurface (*m_eglCreateWindowSurface)(EGLDisplay display, EGLConfig config,
                                         NativeWindowType native_window,
                                         EGLint const *attrib_list);
  EGLBoolean (*m_eglChooseConfig)(EGLDisplay display, EGLint const *attrib_list,
                                  EGLConfig *configs, EGLint config_size,
                                  EGLint *num_config);

  struct wl_egl_window *(*m_wl_egl_window_create)(struct wl_surface *surface,
                                                  int width, int height);
  void (*m_wl_egl_window_resize)(struct wl_egl_window *egl_window, int width,
                                 int height, int dx, int dy);

  static void handle_global(void *data, struct wl_registry *registry,
                            uint32_t name, const char *interface,
                            uint32_t version);
  static void handle_global_remove(void *data, struct wl_registry *registry,
                                   uint32_t name);
  static void xdg_surface_handle_configure(void *data,
                                           struct xdg_surface *xdg_surface,
                                           uint32_t serial);
  static void pointer_button(void *data, struct wl_pointer *pointer,
                             uint32_t serial, uint32_t time, uint32_t button,
                             uint32_t state);
  static void pointer_enter(void *, struct wl_pointer *, uint32_t,
                            struct wl_surface *, wl_fixed_t, wl_fixed_t);
  static void pointer_leave(void *, struct wl_pointer *, uint32_t,
                            struct wl_surface *);
  static void pointer_motion(void *, struct wl_pointer *, uint32_t, wl_fixed_t,
                             wl_fixed_t);
  static void pointer_axis(void *, struct wl_pointer *, uint32_t, uint32_t,
                           wl_fixed_t);
  static void xdg_toplevel_handle_close(void *data,
                                        struct xdg_toplevel *xdg_toplevel);
  static void xdg_toplevel_configure(void *data,
                                     struct xdg_toplevel *xdg_toplevel,
                                     int32_t width, int32_t height,
                                     struct wl_array *states);
  static void xdg_wm_base_handle_ping(void *data,
                                      struct xdg_wm_base *xdg_wm_base,
                                      uint32_t serial);
  static void seat_handle_capabilities(void *data, struct wl_seat *seat,
                                       uint32_t capabilities);
  static void seat_name(void *data, struct wl_seat *seat, const char *name);
  static void keyboard_handle_keymap(void *data, struct wl_keyboard *keyboard,
                                     uint32_t format, int fd, uint32_t size);
  static void keyboard_handle_enter(void *data, struct wl_keyboard *keyboard,
                                    uint32_t serial, struct wl_surface *surface,
                                    struct wl_array *keys);
  static void keyboard_handle_leave(void *data, struct wl_keyboard *keyboard,
                                    uint32_t serial,
                                    struct wl_surface *surface);
  static void keyboard_handle_key(void *data, struct wl_keyboard *keyboard,
                                  uint32_t serial, uint32_t time, uint32_t key,
                                  uint32_t state);
  static void keyboard_handle_modifiers(void *data,
                                        struct wl_keyboard *keyboard,
                                        uint32_t serial,
                                        uint32_t mods_depressed,
                                        uint32_t mods_latched,
                                        uint32_t mods_locked, uint32_t group);
  static void keyboard_handle_repeat_info(void *data,
                                          struct wl_keyboard *keyboard,
                                          int rate, int delay);

  static void output_geometry(void *data, struct wl_output *wl_output,
                              int32_t x, int32_t y, int32_t physical_width,
                              int32_t physical_height, int32_t subpixel,
                              const char *make, const char *model,
                              int32_t transform);
  static void output_mode(void *data, struct wl_output *wl_output,
                          uint32_t flags, int32_t width, int32_t height,
                          int32_t refresh);

  static void surface_enter(void *data, struct wl_surface *wl_surface,
                            struct wl_output *output);

  static void surface_leave(void *data, struct wl_surface *wl_surface,
                            struct wl_output *output);

  static void decoration_configure(
      void *data,
      struct zxdg_toplevel_decoration_v1 *zxdg_toplevel_decoration_v1,
      uint32_t mode);

  static void wl_shm_format(void *data, struct wl_shm *wl_shm, uint32_t format);

  static void logger(const char *fmt, va_list args);

  static void
  drm_name(void *data,
           struct wp_drm_lease_connector_v1 *wp_drm_lease_connector_v1,
           const char *name);
  static void
  drm_description(void *data,
                  struct wp_drm_lease_connector_v1 *wp_drm_lease_connector_v1,
                  const char *description);
  static void
  drm_connector_id(void *data,
                   struct wp_drm_lease_connector_v1 *wp_drm_lease_connector_v1,
                   uint32_t connector_id);
  static void
  drm_done(void *data,
           struct wp_drm_lease_connector_v1 *wp_drm_lease_connector_v1);
  static void
  drm_withdrawn(void *data,
                struct wp_drm_lease_connector_v1 *wp_drm_lease_connector_v1);
  static void
  drm_released(void *data,
               struct wp_drm_lease_device_v1 *wp_drm_lease_device_v1);

  static void
  drm_device_drm_fd(void *data,
                    struct wp_drm_lease_device_v1 *wp_drm_lease_device_v1,
                    int32_t fd);
  static void
  drm_device_connector(void *data,
                       struct wp_drm_lease_device_v1 *wp_drm_lease_device_v1,
                       struct wp_drm_lease_connector_v1 *id);
  static void
  drm_device_done(void *data,
                  struct wp_drm_lease_device_v1 *wp_drm_lease_device_v1);
  static void
  drm_device_released(void *data,
                      struct wp_drm_lease_device_v1 *wp_drm_lease_device_v1);

  static void zones_frame_extents(void *data,
                                  struct xx_zone_item_v1 *xx_zone_item_v1,
                                  int32_t top, int32_t bottom, int32_t left,
                                  int32_t right);
  static void zones_position(void *data,
                             struct xx_zone_item_v1 *xx_zone_item_v1, int32_t x,
                             int32_t y);
  static void zones_position_failed(void *data,
                                    struct xx_zone_item_v1 *xx_zone_item_v1);
  static void zones_closed(void *data, struct xx_zone_item_v1 *xx_zone_item_v1);

  bool configured = false;
  bool running = true;
  void *shm_data = nullptr;

  bool flush_display();

  void apply_flags();

  // Use window positioning as a hack to tell which monitor the window is on.
  // Returns null if not found or if the compositor doesn't support xx_zones.
  struct wl_output *get_current_output();

  friend class Dialog;

public:
  WaylandWindow(std::string title, WindowFlags flags, int width, int height);
  ~WaylandWindow() override;
  WaylandWindow(const WaylandWindow &) = delete;
  WaylandWindow &operator=(const WaylandWindow &) = delete;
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
  Vec2 position() override;
  void set_position(Vec2 pos) override;
  Vec2 get_mouse_position() override;
  Vec2 get_mouse_delta() override;
  Vec2 get_mouse_wheel_move() override;
  void set_mouse_cursor(MouseCursor cursor) override;

  void take_screenshot(std::string fileName) override;
  void open_url(std::string url) override;

  vkInstanceHolder vk_instance_holder() override { return mVkInstanceHolder; };
  VkInstance vk_instance() override;
  VkSurfaceKHR vk_surface() override;

  bool gl_setup() override;

  void gl_swap_buffers() override;
  void gl_make_current() override;

  Window::Backend backend() override { return Window::Backend::Wayland; }
};
