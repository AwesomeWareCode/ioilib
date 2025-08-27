#include "pipewire/core.h"
#include "ioilib/utils/print.hpp"
#include "pipewire.hpp"
#include "pipewire/context.h"
#include "pipewire/thread-loop.h"
#include "spa/utils/defs.h"
#include <cerrno>
#include <cstddef>
#include <cstring>
#include <dlfcn.h>
#include <pipewire/pipewire.h>

PipewireAudioContext::PipewireAudioContext() {
  PW_FUNC_TABLE = PipewireFuncTable();
  if (!PW_FUNC_TABLE.pipewireLoaded) {
    this->mPipewireLoaded = false;
    return;
  }

  pw_init(0, NULL);

  mLoop = pw_thread_loop_new("d", NULL);
  if (!mLoop) {
    panic("Failed to create Pipewire thread loop: {}", strerror(errno));
  }

  mContext = pw_context_new(pw_thread_loop_get_loop(mLoop), NULL, 0);
  if (!mContext) {
    panic("Failed to create the Pipewire context: {}", strerror(errno));
  }

  mCore = pw_context_connect(mContext, NULL, 0);
  if (!mCore) {
    panic("Failed to connect to Pipewire context: {}", strerror(errno));
  }
  mRegistry = pw_core_get_registry(mCore, PW_VERSION_REGISTRY, 0);
  if (!mCore) {
    panic("Failed to get the Pipewire registry object: {}", strerror(errno));
  }

  spa_zero(mRegistryListener);

  int res;

  res = pw_registry_add_listener(mRegistry, &mRegistryListener,
                                 &mRegistryEvents, NULL);
  if (res < 0) {
    panic("Failed to add listener to registry: {}", strerror(res));
  }

  pw_thread_loop_start(mLoop);
}

PipewireAudioContext::~PipewireAudioContext() {
  if (!this->mPipewireLoaded) {
    return;
  }
  int res;

  pw_proxy_destroy((struct pw_proxy *)mRegistry);
  res = pw_core_disconnect(mCore);
  if (res < 0) {
    println("WARNING: Failed to disconnect from Pipewire core: {}",
            strerror(res));
  }
  pw_context_destroy(mContext);
  pw_thread_loop_destroy(mLoop);

  pw_deinit();
}

void PipewireAudioContext::registry_event_global(void *data, uint32_t id,
                                                 uint32_t permissions,
                                                 const char *type,
                                                 uint32_t version,
                                                 const struct spa_dict *props) {
}

void PipewireAudioContext::roundtrip(struct pw_core *core,
                                     struct pw_thread_loop *loop) {};

void PipewireAudioContext::on_core_error(void *data, uint32_t id, int seq,
                                         int res, const char *message) {}

void PipewireAudioContext::on_core_done(void *data, uint32_t id, int seq) {
  //   PipewireAudioContext *d = reinterpret_cast<PipewireAudioContext *>(data);

  //   if (id == PW_ID_CORE && seq == d->mRoundtripData.pending) {
  //     println("quitting pipewire");
  //     // pw_thread_loop_quit(d->mRoundtripData.loop);
  //   }
};
