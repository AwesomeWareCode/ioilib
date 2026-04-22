#pragma once

#include "types.hpp"
#include <cstdint>
#include <filesystem>
#include <functional>
#include <string>

/**
  Callback for audio streams. Set bytes here accordingly
*/
typedef std::function<void(int16_t *out, size_t size, void *)> AudioCallback;

/**
  Stream attached to the AudioContext, which receieves audio data via a callback
  of your choice.
*/
class AudioStream {
  class AudioStreamInner *inner;

  friend class AudioContext;

public:
  IOILIB_EXPORT ~AudioStream(){};

  /**
      Set the callback for the audio stream
    */
  IOILIB_EXPORT void set_callback(AudioCallback callback, void *userdata);

  /**
    Get the stream's volume
  */
  IOILIB_EXPORT double volume();
  /**
    Set the stream's volume
  */
  IOILIB_EXPORT void set_volume(double vol);
};

class Sound {
  struct SoundInner *inner;

  friend class AudioContext;

public:
  IOILIB_EXPORT double volume();
  IOILIB_EXPORT void set_volume(double vol);
  IOILIB_EXPORT void play();
  IOILIB_EXPORT void stop();
  IOILIB_EXPORT void set_looping(bool loop);

  IOILIB_EXPORT bool playing();
  IOILIB_EXPORT bool finished();
  IOILIB_EXPORT void pause();
  IOILIB_EXPORT void resume();

  IOILIB_EXPORT ~Sound();
};

/**
  Audio context corresponding to your OS.
*/
class AudioContext {
  class AudioContextInner *inner;
  AudioContext() {};

public:
  // Create a new AudioContext.
  IOILIB_EXPORT static AudioContext *create();

  // Create a new stream to upload audio into.
  IOILIB_EXPORT AudioStream *new_stream(uint32_t channels, uint32_t rate,
                                        double volume);

  // Whether the audio context has actually been loaded. The AudioContext
  // functions don't throw errors, so this returns false if the OS's audio
  // library is missing.
  IOILIB_EXPORT bool loaded();

  IOILIB_EXPORT Sound load_sound_from_file(std::filesystem::path st,
                                           uint32_t channels = 0,
                                           uint32_t rate = 0);

  IOILIB_EXPORT ~AudioContext(){};
};
