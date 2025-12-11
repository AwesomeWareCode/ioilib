#include "../window.hpp"
#include "ioilib/utils/print.hpp"
#include <fcntl.h>
#include <sys/mman.h>
#include <vector>

bool WaylandWindow::is_fullscreen() { return mFlags.fullscreenMode; }
bool WaylandWindow::is_hidden() { return mFlags.windowHidden; }
bool WaylandWindow::is_minimized() { return mFlags.windowMinimized; }
bool WaylandWindow::is_maximized() { return mFlags.windowMaximized; }
bool WaylandWindow::is_focused() {
  panic("is_focused unimplemented on wayland");
}
void WaylandWindow::toggle_fullscreen() {
  mFlags.fullscreenMode = !mFlags.fullscreenMode;
  this->apply_flags();
}
void WaylandWindow::toggle_borderless_windowed() {
  mFlags.windowUndecorated = !mFlags.windowUndecorated;
  this->apply_flags();
}
void WaylandWindow::maximize() {
  mFlags.windowMaximized = true;
  this->apply_flags();
}
void WaylandWindow::minimize() {
  mFlags.windowMinimized = true;
  this->apply_flags();
}
void WaylandWindow::restore() {
  this->set_window_size(mLastKnownWidth, mLastKnownHeight);
}
void WaylandWindow::set_window_icon(Image image) {
  if (mIconManager != nullptr) {
    if (mIcon != nullptr) {
      xdg_toplevel_icon_v1_destroy(mIcon);
    }
    if (mShmPool != nullptr) {
      wl_shm_pool_destroy(mShmPool);
    }
    if (mIconFD == -1) {
      close(mIconFD);
    }

    auto pixels = image.as_slice();

    char temp_name[] = "/tmp/ioilib-icon-wl-buffer-XXXXXX";
    mIconFD = mkstemp(temp_name);
    unlink(temp_name);

    if (posix_fallocate(mIconFD, 0, pixels.size()) != 0) {
      printf("failure setting up wl_shm: could not fallocate. %s.\n",
             strerror(errno));
      close(mIconFD);
      return;
    }
    if (ftruncate(mIconFD, pixels.size()) != 0) {
      printf("failure setting up wl_shm: could not truncate. %s.\n",
             strerror(errno));
      close(mIconFD);
      return;
    }

    uint8_t *data = (uint8_t *)mmap(NULL, pixels.size(), PROT_WRITE, MAP_SHARED,
                                    mIconFD, 0);

    // convert the data to BGRA because wayland's idea of ARGB is BGRA I guess?
    for (int i = 0; i < pixels.size(); i += 4) {
      data[i] = pixels[i + 2];     // b
      data[i + 1] = pixels[i + 1]; // g
      data[i + 2] = pixels[i];     // r
      data[i + 3] = pixels[i + 3]; // a
    }

    mShmPool = wl_shm_create_pool(mShm, mIconFD, pixels.size());
    mIconBuffer = wl_shm_pool_create_buffer(
        mShmPool, 0, image.width(), image.height(),
        image.width() * image.width_stride(), WL_SHM_FORMAT_ARGB8888);

    mIcon = xdg_toplevel_icon_manager_v1_create_icon(mIconManager);

    xdg_toplevel_icon_v1_add_buffer(mIcon, mIconBuffer, 1);

    xdg_toplevel_icon_manager_v1_set_icon(mIconManager, mXDGTopLevel, mIcon);

    wl_surface_commit(mSurface);
  }
}
void WaylandWindow::set_window_title(std::string title) {
  xdg_toplevel_set_title(mXDGTopLevel, title.c_str());
}

void WaylandWindow::set_window_opacity(float opacity) {
  // panic("set_window_opacity unimplemented on wayland");
}

std::vector<uint8_t> WaylandWindow::get_clipboard_contents() {
  panic("get_clipboard_contents unimplemented on wayland");
}
void WaylandWindow::take_screenshot(std::string fileName) {
  panic("vulkan renderer doesn't implement take_screenshot");
};
void WaylandWindow::open_url(std::string url) {
  panic("vulkan renderer doesn't implement open_url");
};
