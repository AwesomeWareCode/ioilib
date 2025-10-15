#pragma once
#include "miniaudio/miniaudio.h"
#include <ioilib/audio.hpp>

class AudioContextInner {
public:
  ma_context context;
};

class AudioStreamInner {
public:
  ma_device_config deviceConfig;
  ma_device device;
  bool callback_set;
  AudioCallback callback;
  void *callback_ud;
};

struct SoundInner {
  ma_sound sound;
  ma_engine engine;
};
