#include <dlfcn.h>
#include <ioilib/utils/panic.hpp>
#include <stdarg.h>

#define SKIP_DEFINES
#include "wayland.hpp"

WaylandFuncTable *wayland_func_table;

void setup_wayland_func_table() { wayland_func_table = new WaylandFuncTable(); }

WaylandFuncTable::WaylandFuncTable() {
  mWaylandLib = dlopen("libwayland-client.so", RTLD_NOW | RTLD_GLOBAL);
  if (mWaylandLib == nullptr) {
    panic("A Wayland context was requested, but libwayland-client.so "
          "couldn't be found.");
  }

#define LIBLOAD(x)                                                             \
  m_##x = (typeof(m_##x))dlsym(mWaylandLib, #x);                               \
  if (!m_##x)                                                                  \
    panic("Function '" #x "' from 'libwayland-client.so' not "                 \
          "found.");

  LIBLOAD(wl_proxy_marshal_flags)
  LIBLOAD(wl_proxy_destroy)
  LIBLOAD(wl_proxy_add_listener)
  LIBLOAD(wl_proxy_get_version)
  LIBLOAD(wl_display_connect)
  LIBLOAD(wl_display_get_fd)
  LIBLOAD(wl_display_dispatch)
  LIBLOAD(wl_display_dispatch_pending)
  LIBLOAD(wl_display_flush)
  LIBLOAD(wl_display_roundtrip)
  LIBLOAD(wl_display_prepare_read)
  LIBLOAD(wl_display_read_events)
  LIBLOAD(wl_log_set_handler_client)
}
