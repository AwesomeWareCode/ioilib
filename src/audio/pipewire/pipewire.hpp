#include <cstdint>
#include <ioilib/audio.hpp>
#include <ioilib/window.hpp>
#include <mutex>
#include <pipewire/pipewire.h>
#include <spa/param/audio/raw.h>
#include <spa/utils/hook.h>
#include <vector>

class PipewireAudioContext : public AudioContext {
  struct pw_thread_loop *mLoop;
  struct pw_context *mContext;
  struct pw_core *mCore;
  struct pw_registry *mRegistry;
  struct spa_hook mRegistryListener;
  struct spa_hook mCoreListener;

  struct {
    int pending;
    struct pw_thread_loop *loop;
  } mRoundtripData;

  static void registry_event_global(void *data, uint32_t id,
                                    uint32_t permissions, const char *type,
                                    uint32_t version,
                                    const struct spa_dict *props);
  void roundtrip(struct pw_core *core, struct pw_thread_loop *loop);
  static void on_core_done(void *data, uint32_t id, int seq);
  static void on_core_error(void *data, uint32_t id, int seq, int res,
                            const char *message);

  static constexpr struct pw_registry_events mRegistryEvents = {
      .version = PW_VERSION_REGISTRY_EVENTS,
      .global = registry_event_global,
  };

  static constexpr struct pw_core_events mCoreEvents = {
      .version = PW_VERSION_CORE_EVENTS,
      .done = on_core_done,
      .error = on_core_error,
  };

public:
  PipewireAudioContext();
  ~PipewireAudioContext();

  AudioStream *new_stream(uint32_t channels, uint32_t rate,
                          double volume) override;
};

class PipewireAudioStream : public AudioStream {
  struct pw_stream *mStream;
  struct spa_hook mStreamListener;
  struct spa_audio_info_raw mAudioInfo;
  const struct spa_pod *mParams[1];

  std::mutex mMutex;
  std::vector<uint8_t> mData;

  static void on_process(void *userdata);

  static constexpr struct pw_stream_events mStreamEvents = {
      .version = PW_VERSION_STREAM_EVENTS,
      .process = on_process,
  };

  int mAudioStreams;
  int mRate;
  double mVolume;
  void *mUserdata;
  AudioCallback mCallback = nullptr;

public:
  PipewireAudioStream(struct pw_core *, uint32_t channels, uint32_t rate,
                      double volume);
  void set_callback(AudioCallback, void *) override;

  double volume() override;
  void set_volume(double) override;
};