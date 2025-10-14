#include <ioilib/audio.hpp>

extern "C" {
struct RustSoundInner *create_sound_inner();
void drop_sound_inner(struct RustSoundInner *);
bool sound_inner_load_file(struct RustSoundInner *inner, const char *filename,
                           char error[255]);

void sound_inner_callback(int16_t *data, size_t size, void *userdata);
}

struct SoundInner {
  AudioStream *audio;
  struct RustSoundInner *rs;
};

std::expected<Sound, std::string>
AudioContext::load_sound_from_file(const char *st, uint32_t channels,
                                   uint32_t rate) {
  Sound sound;

  sound.inner = (SoundInner *)malloc(sizeof(struct SoundInner));

  sound.inner->rs = create_sound_inner();

  char error[255];

  if (!sound_inner_load_file(sound.inner->rs, st, error)) {
    return std::unexpected(error);
  };

  sound.inner->audio = new_stream(channels, rate, 1.0);
  sound.inner->audio->set_callback(sound_inner_callback, sound.inner->rs);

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

double Sound::volume() { return inner->audio->volume(); }

void Sound::set_volume(double vol) { inner->audio->set_volume(vol); }

void Sound::play() {}
