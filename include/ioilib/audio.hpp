#pragma once

#include "types.hpp"
#include <cstdint>
#include <functional>

/**
  Callback for audio streams. Return bytes here accordingly.

  What you return WILL be controlled by the volume of the stream.
*/
typedef std::function<uint16_t(void *)> AudioCallback;

/**
  Stream attached to the AudioContext, which receieves audio data via a callback
  of your choice.
*/
class AudioStream {
public:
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
};
