#include <ioilib/audio.hpp>
#include <ioilib/window.hpp>

#ifdef linux
#include "pipewire/pipewire.hpp"
#endif

AudioContext *AudioContext::create() {
#ifdef linux
  return new PipewireAudioContext();
#endif
}