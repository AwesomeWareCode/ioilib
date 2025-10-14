#include <cstdint>
#include <ioilib/audio.hpp>
#include <ioilib/window.hpp>
#include <mutex>
#include <pipewire/pipewire.h>
#include <spa/param/audio/raw.h>
#include <spa/utils/hook.h>
#include <vector>

class PipewireAudioContext : public AudioContext {
  bool mPipewireLoaded = true;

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

  static constexpr struct pw_core_events mCoreEvents = {
      .version = PW_VERSION_CORE_EVENTS,
      .error = on_core_error,
  };
  friend class PipewireAudioStream;

public:
  PipewireAudioContext();
  ~PipewireAudioContext();

  AudioStream *new_stream(uint32_t channels, uint32_t rate,
                          double volume) override;

  bool loaded() override;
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
  PipewireAudioStream(PipewireAudioContext *, uint32_t channels, uint32_t rate,
                      double volume);
  ~PipewireAudioStream();
  void set_callback(AudioCallback, void *) override;

  double volume() override;
  void set_volume(double) override;
};

class PipewireFuncTable {
  void *mLibrary;

public:
  bool pipewireLoaded = true;

  PipewireFuncTable();

  struct pw_properties *(*pw_properties_new)(const char *key, ...);
  struct pw_thread_loop *(*pw_thread_loop_new)(const char *name,
                                               const struct spa_dict *props);
  int (*pw_stream_connect)(struct pw_stream *stream,
                           enum spa_direction direction, uint32_t target_id,
                           enum pw_stream_flags flags,
                           const struct spa_pod **params, uint32_t n_params);
  void (*pw_thread_loop_destroy)(struct pw_thread_loop *loop);
  struct pw_core *(*pw_context_connect)(struct pw_context *context,
                                        struct pw_properties *properties,
                                        size_t user_data_size);
  int (*pw_thread_loop_start)(struct pw_thread_loop *loop);
  struct pw_context *(*pw_context_new)(struct pw_loop *main_loop,
                                       struct pw_properties *props,
                                       size_t user_data_size);
  struct pw_loop *(*pw_thread_loop_get_loop)(struct pw_thread_loop *loop);
  void (*pw_stream_add_listener)(struct pw_stream *stream,
                                 struct spa_hook *listener,
                                 const struct pw_stream_events *events,
                                 void *data);
  void (*pw_deinit)();
  int (*pw_core_disconnect)(struct pw_core *core);
  void (*pw_init)(int *argc, char **argv[]);
  void (*pw_proxy_destroy)(struct pw_proxy *proxy);
  struct pw_buffer *(*pw_stream_dequeue_buffer)(struct pw_stream *stream);

  void (*pw_context_destroy)(struct pw_context *context);

  struct pw_stream *(*pw_stream_new)(struct pw_core *core, const char *name,
                                     struct pw_properties *props);
  int (*pw_stream_queue_buffer)(struct pw_stream *stream,
                                struct pw_buffer *buffer);
  void (*pw_thread_loop_lock)(struct pw_thread_loop *loop);
  void (*pw_thread_loop_unlock)(struct pw_thread_loop *loop);
  void (*pw_stream_destroy)(struct pw_stream *stream);
};

extern PipewireFuncTable PW_FUNC_TABLE;

#ifndef NO_PW_DEFS
#define pw_properties_new PW_FUNC_TABLE.pw_properties_new
#define pw_thread_loop_new PW_FUNC_TABLE.pw_thread_loop_new
#define pw_stream_connect PW_FUNC_TABLE.pw_stream_connect
#define pw_thread_loop_destroy PW_FUNC_TABLE.pw_thread_loop_destroy
#define pw_context_connect PW_FUNC_TABLE.pw_context_connect
#define pw_thread_loop_start PW_FUNC_TABLE.pw_thread_loop_start
#define pw_context_new PW_FUNC_TABLE.pw_context_new
#define pw_thread_loop_get_loop PW_FUNC_TABLE.pw_thread_loop_get_loop
#define pw_stream_add_listener PW_FUNC_TABLE.pw_stream_add_listener
#define pw_deinit PW_FUNC_TABLE.pw_deinit
#define pw_core_disconnect PW_FUNC_TABLE.pw_core_disconnect
#define pw_init PW_FUNC_TABLE.pw_init
#define pw_proxy_destroy PW_FUNC_TABLE.pw_proxy_destroy
#define pw_stream_dequeue_buffer PW_FUNC_TABLE.pw_stream_dequeue_buffer
#define pw_stream_new PW_FUNC_TABLE.pw_stream_new
#define pw_context_destroy PW_FUNC_TABLE.pw_context_destroy
#define pw_stream_queue_buffer PW_FUNC_TABLE.pw_stream_queue_buffer
#define pw_thread_loop_lock PW_FUNC_TABLE.pw_thread_loop_lock
#define pw_thread_loop_unlock PW_FUNC_TABLE.pw_thread_loop_unlock
#define pw_stream_destroy PW_FUNC_TABLE.pw_stream_destroy
#endif
