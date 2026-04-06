#pragma once
#include <ioilib/audio.hpp>

class AudioContextInner {
public:
  int dummy;
};

AudioContext *AudioContext::create() {
  AudioContext *aud = new AudioContext();

  aud->inner = new AudioContextInner();

  return aud;
}

bool AudioContext::loaded() { return true; };
Sound AudioContext::load_sound_from_file(std::filesystem::path st,
                                         uint32_t channels, uint32_t rate) {
  Sound sound;
  return sound;
}

class AudioStreamInner {
public:
  int dummy;
};

struct SoundInner {
  int dummy;
};

Sound::~Sound() {}

double Sound::volume() { return 0.0; }

void Sound::set_volume(double vol) {}

void Sound::play() {}
void Sound::stop() {}
void Sound::set_looping(bool loop) {}
