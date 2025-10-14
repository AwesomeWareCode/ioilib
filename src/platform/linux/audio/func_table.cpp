#define NO_PW_DEFS
#include "pipewire.hpp"
#include <dlfcn.h>

PipewireFuncTable PW_FUNC_TABLE;

PipewireFuncTable::PipewireFuncTable() {
  mLibrary = dlopen("libpipewire-0.3.so", RTLD_NOW | RTLD_LOCAL);

  if (mLibrary == nullptr) {
    this->pipewireLoaded = false;
    return;
  }

  this->pw_properties_new =
      (typeof(pw_properties_new))dlsym(mLibrary, "pw_properties_new");
  this->pw_thread_loop_new =
      (typeof(pw_thread_loop_new))dlsym(mLibrary, "pw_thread_loop_new");
  this->pw_stream_connect =
      (typeof(pw_stream_connect))dlsym(mLibrary, "pw_stream_connect");
  this->pw_thread_loop_destroy =
      (typeof(pw_thread_loop_destroy))dlsym(mLibrary, "pw_thread_loop_destroy");
  this->pw_context_connect =
      (typeof(pw_context_connect))dlsym(mLibrary, "pw_context_connect");
  this->pw_thread_loop_start =
      (typeof(pw_thread_loop_start))dlsym(mLibrary, "pw_thread_loop_start");
  this->pw_context_new =
      (typeof(pw_context_new))dlsym(mLibrary, "pw_context_new");
  this->pw_thread_loop_get_loop = (typeof(pw_thread_loop_get_loop))dlsym(
      mLibrary, "pw_thread_loop_get_loop");
  this->pw_stream_add_listener =
      (typeof(pw_stream_add_listener))dlsym(mLibrary, "pw_stream_add_listener");
  this->pw_deinit = (typeof(pw_deinit))dlsym(mLibrary, "pw_deinit");
  this->pw_core_disconnect =
      (typeof(pw_core_disconnect))dlsym(mLibrary, "pw_core_disconnect");
  this->pw_init = (typeof(pw_init))dlsym(mLibrary, "pw_init");
  this->pw_context_destroy =
      (typeof(pw_context_destroy))dlsym(mLibrary, "pw_context_destroy");
  this->pw_proxy_destroy =
      (typeof(pw_proxy_destroy))dlsym(mLibrary, "pw_proxy_destroy");
  this->pw_stream_dequeue_buffer = (typeof(pw_stream_dequeue_buffer))dlsym(
      mLibrary, "pw_stream_dequeue_buffer");
  this->pw_stream_new = (typeof(pw_stream_new))dlsym(mLibrary, "pw_stream_new");
  this->pw_stream_queue_buffer =
      (typeof(pw_stream_queue_buffer))dlsym(mLibrary, "pw_stream_queue_buffer");

  this->pw_thread_loop_lock =
      (typeof(pw_thread_loop_lock))dlsym(mLibrary, "pw_thread_loop_lock");
  this->pw_thread_loop_unlock =
      (typeof(pw_thread_loop_unlock))dlsym(mLibrary, "pw_thread_loop_unlock");
  this->pw_stream_destroy =
      (typeof(pw_stream_destroy))dlsym(mLibrary, "pw_stream_destroy");
}
