#include "pipewire/stream.h"
#include "ioilib/audio.hpp"
#include "ioilib/utils/print.hpp"
#include "pipewire.hpp"
#include "pipewire/thread-loop.h"
#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <spa/param/audio/format-utils.h>
#include <vector>

PipewireAudioStream::PipewireAudioStream(PipewireAudioContext *ctx,
                                         uint32_t channels, uint32_t rate,
                                         double volume)
    : mAudioStreams(channels), mRate(rate), mVolume(volume) {

  if (!ctx->mPipewireLoaded) {
    return;
  }

  uint8_t buffer[1024];
  struct spa_pod_builder b = SPA_POD_BUILDER_INIT(buffer, sizeof(buffer));

  pw_thread_loop_lock(ctx->mLoop);

  this->mStream = pw_stream_new(
      ctx->mCore, "",
      pw_properties_new(PW_KEY_MEDIA_TYPE, "Audio", PW_KEY_MEDIA_CATEGORY,
                        "Playback", PW_KEY_MEDIA_ROLE, "Music", NULL));

  pw_stream_add_listener(mStream, &mStreamListener, &mStreamEvents, this);

  this->mAudioInfo =
      SPA_AUDIO_INFO_RAW_INIT(.format = SPA_AUDIO_FORMAT_S16, .rate = rate,
                              .channels = channels);

  mParams[0] =
      spa_format_audio_raw_build(&b, SPA_PARAM_EnumFormat, &this->mAudioInfo);

  pw_stream_connect(mStream, PW_DIRECTION_OUTPUT, PW_ID_ANY,
                    (enum pw_stream_flags)(PW_STREAM_FLAG_AUTOCONNECT |
                                           PW_STREAM_FLAG_MAP_BUFFERS |
                                           PW_STREAM_FLAG_RT_PROCESS),
                    mParams, 1);
  pw_thread_loop_unlock(ctx->mLoop);
}

AudioStream *PipewireAudioContext::new_stream(uint32_t channels, uint32_t rate,
                                              double volume) {
  return new PipewireAudioStream(this, channels, rate, volume);
}

void PipewireAudioStream::on_process(void *userdata) {
  PipewireAudioStream *self = (PipewireAudioStream *)userdata;

  struct pw_buffer *b;
  struct spa_buffer *spa;
  int16_t *dst;

  if ((b = pw_stream_dequeue_buffer(self->mStream)) == NULL) {
    println("out of buffers: {}", strerror(errno));
    return;
  }

  spa = b->buffer;
  if ((dst = (int16_t *)spa->datas[0].data) == NULL) {
    return;
  }

  int stride = sizeof(int16_t) * self->mAudioStreams;
  int n_frames = spa->datas[0].maxsize / stride;
  if (b->requested) {
    n_frames = SPA_MIN(b->requested, n_frames);
  }

  self->mMutex.lock();
  if (self->mCallback != nullptr) {
    for (int i = 0; i < n_frames; i++) {
      *dst++ = self->mCallback(self->mUserdata) * self->mVolume;
    }
  }
  self->mMutex.unlock();

  spa->datas[0].chunk->offset = 0;
  spa->datas[0].chunk->stride = stride;
  spa->datas[0].chunk->size = n_frames * stride;

  pw_stream_queue_buffer(self->mStream, b);
};

void PipewireAudioStream::set_callback(std::function<uint16_t(void *)> func,
                                       void *userdata) {
  this->mUserdata = userdata;
  this->mCallback = func;
};

double PipewireAudioStream::volume() {
  mMutex.lock();
  double volume = this->mVolume;
  mMutex.unlock();
  return volume;
}
void PipewireAudioStream::set_volume(double val) {
  mMutex.lock();
  this->mVolume = val;
  mMutex.unlock();
}