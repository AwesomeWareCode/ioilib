#include "internal.hpp"
#include "miniaudio/miniaudio.h"
#include <expected>
#include <ioilib/audio.hpp>
#include <ioilib/utils/print.hpp>

#ifdef WIN32
#include <codecvt>
#include <locale>
#endif

std::expected<Sound, std::string>
AudioContext::load_sound_from_file(std::filesystem::path st, uint32_t channels,
                                   uint32_t rate) {
  Sound sound;
  ma_result result;

  sound.inner = new SoundInner{};
  ma_engine_config engine_config = ma_engine_config_init();
  engine_config.channels = channels;
  engine_config.sampleRate = rate;

  if (ma_engine_init(&engine_config, &sound.inner->engine) != MA_SUCCESS) {
    panic("engine initialization failed!");
  }

  if (ma_engine_start(&sound.inner->engine) != MA_SUCCESS) {
    panic("engine initialization failed!");
  };

  auto str = st.string();

  // println("loading {}", st);
  result = ma_sound_init_from_file(&sound.inner->engine, str.c_str(), 0, NULL,
                                   NULL, &sound.inner->sound);
  if (result != MA_SUCCESS) {
    return std::unexpected(format("failed to load sound: {}.", (int)result));
  };

  return sound;
}

Sound::~Sound() {
  // if (inner->audio != nullptr) {
  //   delete inner->audio;
  // }
  // if (inner->rs != nullptr) {
  //   drop_sound_inner(inner->rs);
  // }
}

double Sound::volume() { return 0.0; }

void Sound::set_volume(double vol) {
  ma_sound_set_volume(&this->inner->sound, vol);
}

void Sound::play() {
  if (ma_sound_seek_to_second(&this->inner->sound, 0) != MA_SUCCESS) {
    panic("failed to seek sound.");
  };
  if (ma_sound_start(&this->inner->sound) != MA_SUCCESS) {
    panic("failed to play sound.");
  };
}
void Sound::stop() {
  if (ma_sound_stop(&this->inner->sound) != MA_SUCCESS) {
    panic("failed to stop sound.");
  };
}
void Sound::set_looping(bool loop) {
  ma_sound_set_looping(&this->inner->sound, loop);
}
