#ifdef __linux__
#include "window.hpp"

void WaylandWindow::keyboard_handle_enter(void *data,
                                          struct wl_keyboard *keyboard,
                                          uint32_t serial,
                                          struct wl_surface *surface,
                                          struct wl_array *keys) {}

void WaylandWindow::keyboard_handle_leave(void *data,
                                          struct wl_keyboard *keyboard,
                                          uint32_t serial,
                                          struct wl_surface *surface) {}

void WaylandWindow::keyboard_handle_key(void *data,
                                        struct wl_keyboard *keyboard,
                                        uint32_t serial, uint32_t time,
                                        uint32_t key, uint32_t state) {};

void WaylandWindow::keyboard_handle_modifiers(
    void *data, struct wl_keyboard *keyboard, uint32_t serial,
    uint32_t mods_depressed, uint32_t mods_latched, uint32_t mods_locked,
    uint32_t group) {}
void WaylandWindow::keyboard_handle_repeat_info(void *data,
                                                struct wl_keyboard *keyboard,
                                                int rate, int delay) {}
#endif