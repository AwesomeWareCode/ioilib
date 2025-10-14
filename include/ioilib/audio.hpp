#pragma once

#include <cstdint>
#include <expected>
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

public:
  virtual ~AudioStream() {};

  /**
      Set the callback for the audio stream
    */
  virtual void set_callback(AudioCallback callback, void *userdata) = 0;

  /**
    Get the stream's volume
  */
  virtual double volume() = 0;
  /**
    Set the stream's volume
  */
  virtual void set_volume(double vol) = 0;
};

class Sound {
  struct SoundInner *inner;

  friend class AudioContext;

public:
  double volume();
  void set_volume(double vol);
  void play();
  ~Sound();
};

/**
  Audio context corresponding to your OS.
*/
class AudioContext {
public:
  // Create a new AudioContext.
  static AudioContext *create();

  // Create a new stream to upload audio into.
  virtual AudioStream *new_stream(uint32_t channels, uint32_t rate,
                                  double volume) = 0;

  // Whether the audio context has actually been loaded. The AudioContext
  // functions don't throw errors, so this returns false if the OS's audio
  // library is missing.
  virtual bool loaded() = 0;

  std::expected<Sound, std::string>
  load_sound_from_file(const char *st, uint32_t channels, uint32_t rate);

  virtual ~AudioContext() {};
};
