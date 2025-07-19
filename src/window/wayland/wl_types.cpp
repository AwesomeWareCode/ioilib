#ifdef __linux__
#include "wl_types.hpp"
#include "ioilib/utils/print.hpp"
#include <cstdarg>
#include <dlfcn.h>
#include <stdarg.h>

WaylandFuncTable *wayland_func_table;

void setup_wayland_func_table() {
  wayland_func_table = new WaylandFuncTable();
  println("loading wayland function table");
}

WaylandFuncTable::WaylandFuncTable() {
  mWaylandLib = dlopen("libwayland-client.so", RTLD_NOW | RTLD_GLOBAL);
  if (mWaylandLib == nullptr) {
    panic("A Wayland context was requested, but libwayland-client.so "
          "couldn't be found.");
  }

  mFuncEventQueueDestroy = (wl_func_type_event_queue_destroy *)dlsym(
      mWaylandLib, "wl_event_queue_destroy");
  if (!mFuncEventQueueDestroy) {
    panic("Function 'wl_event_queue_destroy' from 'libwayland-client.so' not "
          "found.");
  };
  mFuncProxyMarshalFlags = (wl_func_type_proxy_marshal_flags *)dlsym(
      mWaylandLib, "wl_proxy_marshal_flags");
  if (!mFuncProxyMarshalFlags) {
    panic("Function 'wl_proxy_marshal_flags' from 'libwayland-client.so' not "
          "found.");
  };
  mFuncProxyMarshalArrayFlags = (wl_func_type_proxy_marshal_array_flags *)dlsym(
      mWaylandLib, "wl_proxy_marshal_array_flags");
  if (!mFuncProxyMarshalArrayFlags) {
    panic("Function 'wl_proxy_marshal_array_flags' from 'libwayland-client.so' "
          "not found.");
  };
  mFuncProxyMarshal =
      (wl_func_type_proxy_marshal *)dlsym(mWaylandLib, "wl_proxy_marshal");
  if (!mFuncProxyMarshal) {
    panic("Function 'wl_proxy_marshal' from 'libwayland-client.so' not found.");
  };
  mFuncProxyMarshalArray = (wl_func_type_proxy_marshal_array *)dlsym(
      mWaylandLib, "wl_proxy_marshal_array");
  if (!mFuncProxyMarshalArray) {
    panic("Function 'wl_proxy_marshal_array' from 'libwayland-client.so' not "
          "found.");
  };
  mFuncProxyCreate =
      (wl_func_type_proxy_create *)dlsym(mWaylandLib, "wl_proxy_create");
  if (!mFuncProxyCreate) {
    panic("Function 'wl_proxy_create' from 'libwayland-client.so' not found.");
  };
  mFuncProxyCreateWrapper = (wl_func_type_proxy_create_wrapper *)dlsym(
      mWaylandLib, "wl_proxy_create_wrapper");
  if (!mFuncProxyCreateWrapper) {
    panic("Function 'wl_proxy_create_wrapper' from 'libwayland-client.so' not "
          "found.");
  };
  mFuncProxyWrapperDestroy = (wl_func_type_proxy_wrapper_destroy *)dlsym(
      mWaylandLib, "wl_proxy_wrapper_destroy");
  if (!mFuncProxyWrapperDestroy) {
    panic("Function 'wl_proxy_wrapper_destroy' from 'libwayland-client.so' not "
          "found.");
  };
  mFuncProxyMarshalConstructor =
      (wl_func_type_proxy_marshal_constructor *)dlsym(
          mWaylandLib, "wl_proxy_marshal_constructor");
  if (!mFuncProxyMarshalConstructor) {
    panic("Function 'wl_proxy_marshal_constructor' from 'libwayland-client.so' "
          "not found.");
  };
  mFuncProxyMarshalConstructorVersioned =
      (wl_func_type_proxy_marshal_constructor_versioned *)dlsym(
          mWaylandLib, "wl_proxy_marshal_constructor_versioned");
  if (!mFuncProxyMarshalConstructorVersioned) {
    panic("Function 'wl_proxy_marshal_constructor_versioned' from "
          "'libwayland-client.so' not found.");
  };
  mFuncProxyMarshalArrayConstructor =
      (wl_func_type_proxy_marshal_array_constructor *)dlsym(
          mWaylandLib, "wl_proxy_marshal_array_constructor");
  if (!mFuncProxyMarshalArrayConstructor) {
    panic("Function 'wl_proxy_marshal_array_constructor' from "
          "'libwayland-client.so' not found.");
  };
  mFuncProxyMarshalArrayConstructorVersioned =
      (wl_func_type_proxy_marshal_array_constructor_versioned *)dlsym(
          mWaylandLib, "wl_proxy_marshal_array_constructor_versioned");
  if (!mFuncProxyMarshalArrayConstructorVersioned) {
    panic("Function 'wl_proxy_marshal_array_constructor_versioned' from "
          "'libwayland-client.so' not found.");
  };
  mFuncProxyDestroy =
      (wl_func_type_proxy_destroy *)dlsym(mWaylandLib, "wl_proxy_destroy");
  if (!mFuncProxyDestroy) {
    panic("Function 'wl_proxy_destroy' from 'libwayland-client.so' not found.");
  };
  mFuncProxyAddListener = (wl_func_type_proxy_add_listener *)dlsym(
      mWaylandLib, "wl_proxy_add_listener");
  if (!mFuncProxyAddListener) {
    panic("Function 'wl_proxy_add_listener' from 'libwayland-client.so' not "
          "found.");
  };
  mFuncProxyGetListener = (wl_func_type_proxy_get_listener *)dlsym(
      mWaylandLib, "wl_proxy_get_listener");
  if (!mFuncProxyGetListener) {
    panic("Function 'wl_proxy_get_listener' from 'libwayland-client.so' not "
          "found.");
  };
  mFuncProxyAddDispatcher = (wl_func_type_proxy_add_dispatcher *)dlsym(
      mWaylandLib, "wl_proxy_add_dispatcher");
  if (!mFuncProxyAddDispatcher) {
    panic("Function 'wl_proxy_add_dispatcher' from 'libwayland-client.so' not "
          "found.");
  };
  mFuncProxySetUserData = (wl_func_type_proxy_set_user_data *)dlsym(
      mWaylandLib, "wl_proxy_set_user_data");
  if (!mFuncProxySetUserData) {
    panic("Function 'wl_proxy_set_user_data' from 'libwayland-client.so' not "
          "found.");
  };
  mFuncProxyGetUserData = (wl_func_type_proxy_get_user_data *)dlsym(
      mWaylandLib, "wl_proxy_get_user_data");
  if (!mFuncProxyGetUserData) {
    panic("Function 'wl_proxy_get_user_data' from 'libwayland-client.so' not "
          "found.");
  };
  mFuncProxyGetVersion = (wl_func_type_proxy_get_version *)dlsym(
      mWaylandLib, "wl_proxy_get_version");
  if (!mFuncProxyGetVersion) {
    panic("Function 'wl_proxy_get_version' from 'libwayland-client.so' not "
          "found.");
  };
  mFuncProxyGetID =
      (wl_func_type_proxy_get_id *)dlsym(mWaylandLib, "wl_proxy_get_id");
  if (!mFuncProxyGetID) {
    panic("Function 'wl_proxy_get_id' from 'libwayland-client.so' not found.");
  };
  mFuncProxySetTag =
      (wl_func_type_proxy_set_tag *)dlsym(mWaylandLib, "wl_proxy_set_tag");
  if (!mFuncProxySetTag) {
    panic("Function 'wl_proxy_set_tag' from 'libwayland-client.so' not found.");
  };
  mFuncProxyGetTag =
      (wl_func_type_proxy_get_tag *)dlsym(mWaylandLib, "wl_proxy_get_tag");
  if (!mFuncProxyGetTag) {
    panic("Function 'wl_proxy_get_tag' from 'libwayland-client.so' not found.");
  };
  mFuncProxyGetClass =
      (wl_func_type_proxy_get_class *)dlsym(mWaylandLib, "wl_proxy_get_class");
  if (!mFuncProxyGetClass) {
    panic(
        "Function 'wl_proxy_get_class' from 'libwayland-client.so' not found.");
  };
  mFuncProxyGetDisplay = (wl_func_type_proxy_get_display *)dlsym(
      mWaylandLib, "wl_proxy_get_display");
  if (!mFuncProxyGetDisplay) {
    panic("Function 'wl_proxy_get_display' from 'libwayland-client.so' not "
          "found.");
  };
  mFuncProxySetQueue =
      (wl_func_type_proxy_set_queue *)dlsym(mWaylandLib, "wl_proxy_set_queue");
  if (!mFuncProxySetQueue) {
    panic(
        "Function 'wl_proxy_set_queue' from 'libwayland-client.so' not found.");
  };
  mFuncProxyGetQueue =
      (wl_func_type_proxy_get_queue *)dlsym(mWaylandLib, "wl_proxy_get_queue");
  if (!mFuncProxyGetQueue) {
    panic(
        "Function 'wl_proxy_get_queue' from 'libwayland-client.so' not found.");
  };
  mFuncEventQueueGetName = (wl_func_type_event_queue_get_name *)dlsym(
      mWaylandLib, "wl_event_queue_get_name");
  if (!mFuncEventQueueGetName) {
    panic("Function 'wl_event_queue_get_name' from 'libwayland-client.so' not "
          "found.");
  };
  mFuncDisplayConnect =
      (wl_func_type_display_connect *)dlsym(mWaylandLib, "wl_display_connect");
  if (!mFuncDisplayConnect) {
    panic(
        "Function 'wl_display_connect' from 'libwayland-client.so' not found.");
  };
  mFuncDisplayConnectToFd = (wl_func_type_display_connect_to_fd *)dlsym(
      mWaylandLib, "wl_display_connect_to_fd");
  if (!mFuncDisplayConnectToFd) {
    panic("Function 'wl_display_connect_to_fd' from 'libwayland-client.so' not "
          "found.");
  };
  mFuncDisplayDisconnect = (wl_func_type_display_disconnect *)dlsym(
      mWaylandLib, "wl_display_disconnect");
  if (!mFuncDisplayDisconnect) {
    panic("Function 'wl_display_disconnect' from 'libwayland-client.so' not "
          "found.");
  };
  mFuncDisplayGetFD =
      (wl_func_type_display_get_fd *)dlsym(mWaylandLib, "wl_display_get_fd");
  if (!mFuncDisplayGetFD) {
    panic(
        "Function 'wl_display_get_fd' from 'libwayland-client.so' not found.");
  };
  mFuncDisplayDispatch = (wl_func_type_display_dispatch *)dlsym(
      mWaylandLib, "wl_display_dispatch");
  if (!mFuncDisplayDispatch) {
    panic("Function 'wl_display_dispatch' from 'libwayland-client.so' not "
          "found.");
  };
  mFuncDisplayDispatchQueue = (wl_func_type_display_dispatch_queue *)dlsym(
      mWaylandLib, "wl_display_dispatch_queue");
  if (!mFuncDisplayDispatchQueue) {
    panic("Function 'wl_display_dispatch_queue' from 'libwayland-client.so' "
          "not found.");
  };
  mFuncDisplayDispatchQueuePending =
      (wl_func_type_display_dispatch_queue_pending *)dlsym(
          mWaylandLib, "wl_display_dispatch_queue_pending");
  if (!mFuncDisplayDispatchQueuePending) {
    panic("Function 'wl_display_dispatch_queue_pending' from "
          "'libwayland-client.so' not found.");
  };
  mFuncDisplayDispatchPending = (wl_func_type_display_dispatch_pending *)dlsym(
      mWaylandLib, "wl_display_dispatch_pending");
  if (!mFuncDisplayDispatchPending) {
    panic("Function 'wl_display_dispatch_pending' from 'libwayland-client.so' "
          "not found.");
  };
  mFuncDisplayGetError = (wl_func_type_display_get_error *)dlsym(
      mWaylandLib, "wl_display_get_error");
  if (!mFuncDisplayGetError) {
    panic("Function 'wl_display_get_error' from 'libwayland-client.so' not "
          "found.");
  };
  mFuncDisplayGetProtocolError =
      (wl_func_type_display_get_protocol_error *)dlsym(
          mWaylandLib, "wl_display_get_protocol_error");
  if (!mFuncDisplayGetProtocolError) {
    panic("Function 'wl_display_get_protocol_error' from "
          "'libwayland-client.so' not found.");
  };
  mFuncDisplayFlush =
      (wl_func_type_display_flush *)dlsym(mWaylandLib, "wl_display_flush");
  if (!mFuncDisplayFlush) {
    panic("Function 'wl_display_flush' from 'libwayland-client.so' not found.");
  };
  mFuncDisplayRoundtripQueue = (wl_func_type_display_roundtrip_queue *)dlsym(
      mWaylandLib, "wl_display_roundtrip_queue");
  if (!mFuncDisplayRoundtripQueue) {
    panic("Function 'wl_display_roundtrip_queue' from 'libwayland-client.so' "
          "not found.");
  };
  mFuncDisplayRoundtrip = (wl_func_type_display_roundtrip *)dlsym(
      mWaylandLib, "wl_display_roundtrip");
  if (!mFuncDisplayRoundtrip) {
    panic("Function 'wl_display_roundtrip' from 'libwayland-client.so' not "
          "found.");
  };
  mFuncDisplayCreateQueue = (wl_func_type_display_create_queue *)dlsym(
      mWaylandLib, "wl_display_create_queue");
  if (!mFuncDisplayCreateQueue) {
    panic("Function 'wl_display_create_queue' from 'libwayland-client.so' not "
          "found.");
  };
  mFuncDisplayCreateQueueWithName =
      (wl_func_type_display_create_queue_with_name *)dlsym(
          mWaylandLib, "wl_display_create_queue_with_name");
  if (!mFuncDisplayCreateQueueWithName) {
    panic("Function 'wl_display_create_queue_with_name' from "
          "'libwayland-client.so' not found.");
  };
  mFuncDisplayPrepareReadQueue =
      (wl_func_type_display_prepare_read_queue *)dlsym(
          mWaylandLib, "wl_display_prepare_read_queue");
  if (!mFuncDisplayPrepareReadQueue) {
    panic("Function 'wl_display_prepare_read_queue' from "
          "'libwayland-client.so' not found.");
  };
  mFuncDisplayPrepareRead = (wl_func_type_display_prepare_read *)dlsym(
      mWaylandLib, "wl_display_prepare_read");
  if (!mFuncDisplayPrepareRead) {
    panic("Function 'wl_display_prepare_read' from 'libwayland-client.so' not "
          "found.");
  };
  mFuncDisplayCancelRead = (wl_func_type_display_cancel_read *)dlsym(
      mWaylandLib, "wl_display_cancel_read");
  if (!mFuncDisplayCancelRead) {
    panic("Function 'wl_display_cancel_read' from 'libwayland-client.so' not "
          "found.");
  };
  mFuncDisplayReadEvents = (wl_func_type_display_read_events *)dlsym(
      mWaylandLib, "wl_display_read_events");
  if (!mFuncDisplayReadEvents) {
    panic("Function 'wl_display_read_events' from 'libwayland-client.so' not "
          "found.");
  };
  mFuncLogSetHandlerClient = (wl_func_type_log_set_handler_client *)dlsym(
      mWaylandLib, "wl_log_set_handler_client");
  if (!mFuncLogSetHandlerClient) {
    panic("Function 'wl_log_set_handler_client' from 'libwayland-client.so' "
          "not found.");
  };
  mFuncDisplaySetMaxBufferSize =
      (wl_func_type_display_set_max_buffer_size *)dlsym(
          mWaylandLib, "wl_display_set_max_buffer_size");
  if (!mFuncDisplaySetMaxBufferSize) {
    panic("Function 'wl_display_set_max_buffer_size' from "
          "'libwayland-client.so' not found.");
  };
}
#endif