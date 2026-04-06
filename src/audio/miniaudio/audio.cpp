#include <ioilib/audio.hpp>
#include <ioilib/utils/print.hpp>

#include "internal.hpp"

static void callback_handoff(ma_device *device, void *output,
                             const void *_input, ma_uint32 frameCount) {
  auto inner = (class AudioStreamInner *)device->pUserData;
  if (inner->callback_set) {
    (inner->callback)((int16_t *)output, frameCount, inner->callback_ud);
  }
}
AudioContext *AudioContext::create() {
  AudioContext *aud = new AudioContext();

  aud->inner = new AudioContextInner();
  ma_context_config ctx_config = ma_context_config_init();

  if (ma_context_init(NULL, 0, &ctx_config, &aud->inner->context) !=
      MA_SUCCESS) {
    panic("context initialization failed!");
  };

  return aud;
}

AudioStream *AudioContext::new_stream(uint32_t channels, unsigned int rate,
                                      double volume) {
  AudioStream *stream = new AudioStream();

  stream->inner = new AudioStreamInner();

  stream->inner->deviceConfig = ma_device_config_init(ma_device_type_playback);
  stream->inner->deviceConfig.playback.format = ma_format_s16;
  stream->inner->deviceConfig.playback.channels = channels;
  stream->inner->deviceConfig.sampleRate = rate;
  stream->inner->deviceConfig.dataCallback = callback_handoff;
  stream->inner->deviceConfig.pUserData = stream->inner;

  if (ma_device_init(&inner->context, &stream->inner->deviceConfig,
                     &stream->inner->device) != MA_SUCCESS) {
    panic("audio initialization failed!");
  }

  stream->inner->callback_set = false;

  ma_device_start(&stream->inner->device);

  return stream;
}

double AudioStream::volume() { return 0.0; }

void AudioStream::set_volume(double val) {}

void AudioStream::set_callback(AudioCallback cb, void *userdata) {
  inner->callback = cb;
  inner->callback_ud = userdata;
  inner->callback_set = true;
}
