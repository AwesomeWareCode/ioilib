#pragma once
#include <inttypes.h>
#include <math.h>
#include <stdarg.h>
#include <stddef.h>
#define WL_EXPORT __attribute__((visibility("default")))
#if defined(__GNUC__) && __GNUC__ >= 4
#define WL_PRINTF(x, y) __attribute__((__format__(__printf__, x, y)))
#else
#define WL_PRINTF(x, y)
#endif
#if __STDC_VERSION__ >= 202311L
#define WL_TYPEOF(expr) typeof(expr)
#else
#define WL_TYPEOF(expr) __typeof__(expr)
#endif
#define WL_MARSHAL_FLAG_DESTROY (1 << 0)
struct wl_object;
struct wl_message {
  const char *name;
  const char *signature;
  const struct wl_interface **types;
};
struct wl_interface {
  const char *name;
  int version;
  int method_count;
  const struct wl_message *methods;
  int event_count;
  const struct wl_message *events;
};
struct wl_list {
  struct wl_list *prev;
  struct wl_list *next;
};
#define wl_container_of(ptr, sample, member)                                   \
  (WL_TYPEOF(sample))((char *)(ptr) - offsetof(WL_TYPEOF(*sample), member))
#define wl_list_for_each(pos, head, member)                                    \
  for (pos = wl_container_of((head)->next, pos, member);                       \
       &pos->member != (head);                                                 \
       pos = wl_container_of(pos->member.next, pos, member))
#define wl_list_for_each_safe(pos, tmp, head, member)                          \
  for (pos = wl_container_of((head)->next, pos, member),                       \
      tmp = wl_container_of((pos)->member.next, tmp, member);                  \
       &pos->member != (head);                                                 \
       pos = tmp, tmp = wl_container_of(pos->member.next, tmp, member))
#define wl_list_for_each_reverse(pos, head, member)                            \
  for (pos = wl_container_of((head)->prev, pos, member);                       \
       &pos->member != (head);                                                 \
       pos = wl_container_of(pos->member.prev, pos, member))
#define wl_list_for_each_reverse_safe(pos, tmp, head, member)                  \
  for (pos = wl_container_of((head)->prev, pos, member),                       \
      tmp = wl_container_of((pos)->member.prev, tmp, member);                  \
       &pos->member != (head);                                                 \
       pos = tmp, tmp = wl_container_of(pos->member.prev, tmp, member))
struct wl_array {
  size_t size;
  size_t alloc;
  uint32_t *data;
};
#define wl_array_for_each(pos, array)                                          \
  for (pos = (array)->data;                                                    \
       (array)->size != 0 &&                                                   \
       (const char *)pos < ((const char *)(array)->data + (array)->size);      \
       (pos)++)
typedef int32_t wl_fixed_t;
static inline double wl_fixed_to_double(wl_fixed_t f) { return f / 256.0; }
static inline wl_fixed_t wl_fixed_from_double(double d) {
  return (wl_fixed_t)(d * 256.0);
}
static inline int wl_fixed_to_int(wl_fixed_t f) { return f / 256; }
static inline wl_fixed_t wl_fixed_from_int(int i) { return i * 256; }
union wl_argument {
  int32_t i;
  uint32_t u;
  wl_fixed_t f;
  const char *s;
  struct wl_object *o;
  uint32_t n;
  struct wl_array *a;
  int32_t h;
};
typedef int (*wl_dispatcher_func_t)(const void *user_data, void *target,
                                    uint32_t opcode,
                                    const struct wl_message *msg,
                                    union wl_argument *args);
typedef void (*wl_log_func_t)(const char *fmt, va_list args) WL_PRINTF(1, 0);
enum wl_iterator_result { WL_ITERATOR_STOP, WL_ITERATOR_CONTINUE };
typedef int (*wl_dispatcher_func_t)(const void *user_data, void *target,
                                    uint32_t opcode,
                                    const struct wl_message *msg,
                                    union wl_argument *args);
typedef void (*wl_log_func_t)(const char *fmt, va_list args) WL_PRINTF(1, 0);
typedef void(wl_func_type_event_queue_destroy)(struct wl_event_queue *queue);
typedef struct wl_proxy *(
    wl_func_type_proxy_marshal_flags)(struct wl_proxy * proxy, uint32_t opcode,
                                      const struct wl_interface *interface,
                                      uint32_t version, uint32_t flags, ...);
typedef struct wl_proxy *(
    wl_func_type_proxy_marshal_array_flags)(struct wl_proxy * proxy,
                                            uint32_t opcode,
                                            const struct wl_interface
                                                *interface,
                                            uint32_t version, uint32_t flags,
                                            union wl_argument *args);
typedef void(wl_func_type_proxy_marshal)(struct wl_proxy *p, uint32_t opcode,
                                         ...);
typedef void(wl_func_type_proxy_marshal_array)(struct wl_proxy *p,
                                               uint32_t opcode,
                                               union wl_argument *args);
typedef struct wl_proxy *(
    wl_func_type_proxy_create)(struct wl_proxy * factory,
                               const struct wl_interface *interface);
typedef void *(wl_func_type_proxy_create_wrapper)(void *proxy);
typedef void(wl_func_type_proxy_wrapper_destroy)(void *proxy_wrapper);
typedef struct wl_proxy *(
    wl_func_type_proxy_marshal_constructor)(struct wl_proxy * proxy,
                                            uint32_t opcode,
                                            const struct wl_interface
                                                *interface,
                                            ...);
typedef struct wl_proxy *(
    wl_func_type_proxy_marshal_constructor_versioned)(struct wl_proxy * proxy,
                                                      uint32_t opcode,
                                                      const struct wl_interface
                                                          *interface,
                                                      uint32_t version, ...);
typedef struct wl_proxy *(
    wl_func_type_proxy_marshal_array_constructor)(struct wl_proxy * proxy,
                                                  uint32_t opcode,
                                                  union wl_argument *args,
                                                  const struct wl_interface
                                                      *interface);
typedef struct wl_proxy *(
    wl_func_type_proxy_marshal_array_constructor_versioned)(struct wl_proxy *
                                                                proxy,
                                                            uint32_t opcode,
                                                            union wl_argument
                                                                *args,
                                                            const struct
                                                            wl_interface
                                                                *interface,
                                                            uint32_t version);
typedef void(wl_func_type_proxy_destroy)(struct wl_proxy *proxy);
typedef int(wl_func_type_proxy_add_listener)(struct wl_proxy *proxy,
                                             void (**implementation)(void),
                                             void *data);
typedef const void *(wl_func_type_proxy_get_listener)(struct wl_proxy * proxy);
typedef int(wl_func_type_proxy_add_dispatcher)(
    struct wl_proxy *proxy, wl_dispatcher_func_t dispatcher_func,
    const void *dispatcher_data, void *data);
typedef void(wl_func_type_proxy_set_user_data)(struct wl_proxy *proxy,
                                               void *user_data);
typedef void *(wl_func_type_proxy_get_user_data)(struct wl_proxy * proxy);
typedef uint32_t(wl_func_type_proxy_get_version)(struct wl_proxy *proxy);
typedef uint32_t(wl_func_type_proxy_get_id)(struct wl_proxy *proxy);
typedef void(wl_func_type_proxy_set_tag)(struct wl_proxy *proxy,
                                         const char *const *tag);
typedef const char *const *(wl_func_type_proxy_get_tag)(struct wl_proxy *
                                                        proxy);
typedef const char *(wl_func_type_proxy_get_class)(struct wl_proxy * proxy);
typedef struct wl_display *(wl_func_type_proxy_get_display)(struct wl_proxy *
                                                            proxy);
typedef void(wl_func_type_proxy_set_queue)(struct wl_proxy *proxy,
                                           struct wl_event_queue *queue);
typedef struct wl_event_queue *(
    wl_func_type_proxy_get_queue)(const struct wl_proxy *proxy);
typedef const char *(
    wl_func_type_event_queue_get_name)(const struct wl_event_queue *queue);
typedef struct wl_display *(wl_func_type_display_connect)(const char *name);
typedef struct wl_display *(wl_func_type_display_connect_to_fd)(int fd);
typedef void(wl_func_type_display_disconnect)(struct wl_display *display);
typedef int(wl_func_type_display_get_fd)(struct wl_display *display);
typedef int(wl_func_type_display_dispatch)(struct wl_display *display);
typedef int(wl_func_type_display_dispatch_queue)(struct wl_display *display,
                                                 struct wl_event_queue *queue);
typedef int(wl_func_type_display_dispatch_queue_pending)(
    struct wl_display *display, struct wl_event_queue *queue);
typedef int(wl_func_type_display_dispatch_pending)(struct wl_display *display);
typedef int(wl_func_type_display_get_error)(struct wl_display *display);
typedef uint32_t(wl_func_type_display_get_protocol_error)(
    struct wl_display *display, const struct wl_interface **interface,
    uint32_t *id);
typedef int(wl_func_type_display_flush)(struct wl_display *display);
typedef int(wl_func_type_display_roundtrip_queue)(struct wl_display *display,
                                                  struct wl_event_queue *queue);
typedef int(wl_func_type_display_roundtrip)(struct wl_display *display);
typedef struct wl_event_queue *(
    wl_func_type_display_create_queue)(struct wl_display * display);
typedef struct wl_event_queue *(
    wl_func_type_display_create_queue_with_name)(struct wl_display * display,
                                                 const char *name);
typedef int(wl_func_type_display_prepare_read_queue)(
    struct wl_display *display, struct wl_event_queue *queue);
typedef int(wl_func_type_display_prepare_read)(struct wl_display *display);
typedef void(wl_func_type_display_cancel_read)(struct wl_display *display);
typedef int(wl_func_type_display_read_events)(struct wl_display *display);
typedef void(wl_func_type_log_set_handler_client)(wl_log_func_t handler);
typedef void(wl_func_type_display_set_max_buffer_size)(
    struct wl_display *display, size_t max_buffer_size);
void wl_event_queue_destroy(struct wl_event_queue *queue);
struct wl_proxy *wl_proxy_marshal_flags(struct wl_proxy *proxy, uint32_t opcode,
                                        const struct wl_interface *interface,
                                        uint32_t version, uint32_t flags, ...);
struct wl_proxy *
wl_proxy_marshal_array_flags(struct wl_proxy *proxy, uint32_t opcode,
                             const struct wl_interface *interface,
                             uint32_t version, uint32_t flags,
                             union wl_argument *args);
void wl_proxy_marshal(struct wl_proxy *p, uint32_t opcode, ...);
void wl_proxy_marshal_array(struct wl_proxy *p, uint32_t opcode,
                            union wl_argument *args);
struct wl_proxy *wl_proxy_create(struct wl_proxy *factory,
                                 const struct wl_interface *interface);
void *wl_proxy_create_wrapper(void *proxy);
void wl_proxy_wrapper_destroy(void *proxy_wrapper);
struct wl_proxy *
wl_proxy_marshal_constructor(struct wl_proxy *proxy, uint32_t opcode,
                             const struct wl_interface *interface, ...);
struct wl_proxy *
wl_proxy_marshal_constructor_versioned(struct wl_proxy *proxy, uint32_t opcode,
                                       const struct wl_interface *interface,
                                       uint32_t version, ...);
struct wl_proxy *
wl_proxy_marshal_array_constructor(struct wl_proxy *proxy, uint32_t opcode,
                                   union wl_argument *args,
                                   const struct wl_interface *interface);
struct wl_proxy *wl_proxy_marshal_array_constructor_versioned(
    struct wl_proxy *proxy, uint32_t opcode, union wl_argument *args,
    const struct wl_interface *interface, uint32_t version);
void wl_proxy_destroy(struct wl_proxy *proxy);
int wl_proxy_add_listener(struct wl_proxy *proxy, void (**implementation)(void),
                          void *data);
const void *wl_proxy_get_listener(struct wl_proxy *proxy);
int wl_proxy_add_dispatcher(struct wl_proxy *proxy,
                            wl_dispatcher_func_t dispatcher_func,
                            const void *dispatcher_data, void *data);
void wl_proxy_set_user_data(struct wl_proxy *proxy, void *user_data);
void *wl_proxy_get_user_data(struct wl_proxy *proxy);
uint32_t wl_proxy_get_version(struct wl_proxy *proxy);
uint32_t wl_proxy_get_id(struct wl_proxy *proxy);
void wl_proxy_set_tag(struct wl_proxy *proxy, const char *const *tag);
const char *const *wl_proxy_get_tag(struct wl_proxy *proxy);
const char *wl_proxy_get_class(struct wl_proxy *proxy);
struct wl_display *wl_proxy_get_display(struct wl_proxy *proxy);
void wl_proxy_set_queue(struct wl_proxy *proxy, struct wl_event_queue *queue);
struct wl_event_queue *wl_proxy_get_queue(const struct wl_proxy *proxy);
const char *wl_event_queue_get_name(const struct wl_event_queue *queue);
struct wl_display *wl_display_connect(const char *name);
struct wl_display *wl_display_connect_to_fd(int fd);
void wl_display_disconnect(struct wl_display *display);
int wl_display_get_fd(struct wl_display *display);
int wl_display_dispatch(struct wl_display *display);
int wl_display_dispatch_queue(struct wl_display *display,
                              struct wl_event_queue *queue);
int wl_display_dispatch_queue_pending(struct wl_display *display,
                                      struct wl_event_queue *queue);
int wl_display_dispatch_pending(struct wl_display *display);
int wl_display_get_error(struct wl_display *display);
uint32_t wl_display_get_protocol_error(struct wl_display *display,
                                       const struct wl_interface **interface,
                                       uint32_t *id);
int wl_display_flush(struct wl_display *display);
int wl_display_roundtrip_queue(struct wl_display *display,
                               struct wl_event_queue *queue);
int wl_display_roundtrip(struct wl_display *display);
struct wl_event_queue *wl_display_create_queue(struct wl_display *display);
struct wl_event_queue *
wl_display_create_queue_with_name(struct wl_display *display, const char *name);
int wl_display_prepare_read_queue(struct wl_display *display,
                                  struct wl_event_queue *queue);
int wl_display_prepare_read(struct wl_display *display);
void wl_display_cancel_read(struct wl_display *display);
int wl_display_read_events(struct wl_display *display);
void wl_log_set_handler_client(wl_log_func_t handler);
void wl_display_set_max_buffer_size(struct wl_display *display,
                                    size_t max_buffer_size);
class WaylandFuncTable {
public:
  void *mWaylandLib = NULL;
  wl_func_type_event_queue_destroy *mFuncEventQueueDestroy = nullptr;
  wl_func_type_proxy_marshal_flags *mFuncProxyMarshalFlags = nullptr;
  wl_func_type_proxy_marshal_array_flags *mFuncProxyMarshalArrayFlags = nullptr;
  wl_func_type_proxy_marshal *mFuncProxyMarshal = nullptr;
  wl_func_type_proxy_marshal_array *mFuncProxyMarshalArray = nullptr;
  wl_func_type_proxy_create *mFuncProxyCreate = nullptr;
  wl_func_type_proxy_create_wrapper *mFuncProxyCreateWrapper = nullptr;
  wl_func_type_proxy_wrapper_destroy *mFuncProxyWrapperDestroy = nullptr;
  wl_func_type_proxy_marshal_constructor *mFuncProxyMarshalConstructor =
      nullptr;
  wl_func_type_proxy_marshal_constructor_versioned
      *mFuncProxyMarshalConstructorVersioned = nullptr;
  wl_func_type_proxy_marshal_array_constructor
      *mFuncProxyMarshalArrayConstructor = nullptr;
  wl_func_type_proxy_marshal_array_constructor_versioned
      *mFuncProxyMarshalArrayConstructorVersioned = nullptr;
  wl_func_type_proxy_destroy *mFuncProxyDestroy = nullptr;
  wl_func_type_proxy_add_listener *mFuncProxyAddListener = nullptr;
  wl_func_type_proxy_get_listener *mFuncProxyGetListener = nullptr;
  wl_func_type_proxy_add_dispatcher *mFuncProxyAddDispatcher = nullptr;
  wl_func_type_proxy_set_user_data *mFuncProxySetUserData = nullptr;
  wl_func_type_proxy_get_user_data *mFuncProxyGetUserData = nullptr;
  wl_func_type_proxy_get_version *mFuncProxyGetVersion = nullptr;
  wl_func_type_proxy_get_id *mFuncProxyGetID = nullptr;
  wl_func_type_proxy_set_tag *mFuncProxySetTag = nullptr;
  wl_func_type_proxy_get_tag *mFuncProxyGetTag = nullptr;
  wl_func_type_proxy_get_class *mFuncProxyGetClass = nullptr;
  wl_func_type_proxy_get_display *mFuncProxyGetDisplay = nullptr;
  wl_func_type_proxy_set_queue *mFuncProxySetQueue = nullptr;
  wl_func_type_proxy_get_queue *mFuncProxyGetQueue = nullptr;
  wl_func_type_event_queue_get_name *mFuncEventQueueGetName = nullptr;
  wl_func_type_display_connect *mFuncDisplayConnect = nullptr;
  wl_func_type_display_connect_to_fd *mFuncDisplayConnectToFd = nullptr;
  wl_func_type_display_disconnect *mFuncDisplayDisconnect = nullptr;
  wl_func_type_display_get_fd *mFuncDisplayGetFD = nullptr;
  wl_func_type_display_dispatch *mFuncDisplayDispatch = nullptr;
  wl_func_type_display_dispatch_queue *mFuncDisplayDispatchQueue = nullptr;
  wl_func_type_display_dispatch_queue_pending
      *mFuncDisplayDispatchQueuePending = nullptr;
  wl_func_type_display_dispatch_pending *mFuncDisplayDispatchPending = nullptr;
  wl_func_type_display_get_error *mFuncDisplayGetError = nullptr;
  wl_func_type_display_get_protocol_error *mFuncDisplayGetProtocolError =
      nullptr;
  wl_func_type_display_flush *mFuncDisplayFlush = nullptr;
  wl_func_type_display_roundtrip_queue *mFuncDisplayRoundtripQueue = nullptr;
  wl_func_type_display_roundtrip *mFuncDisplayRoundtrip = nullptr;
  wl_func_type_display_create_queue *mFuncDisplayCreateQueue = nullptr;
  wl_func_type_display_create_queue_with_name *mFuncDisplayCreateQueueWithName =
      nullptr;
  wl_func_type_display_prepare_read_queue *mFuncDisplayPrepareReadQueue =
      nullptr;
  wl_func_type_display_prepare_read *mFuncDisplayPrepareRead = nullptr;
  wl_func_type_display_cancel_read *mFuncDisplayCancelRead = nullptr;
  wl_func_type_display_read_events *mFuncDisplayReadEvents = nullptr;
  wl_func_type_log_set_handler_client *mFuncLogSetHandlerClient = nullptr;
  wl_func_type_display_set_max_buffer_size *mFuncDisplaySetMaxBufferSize =
      nullptr;
  WaylandFuncTable();
};
extern WaylandFuncTable *wayland_func_table;
// Setup the function table for Wayland. Must be called before any calls to
// Wayland.
void setup_wayland_func_table();
#define wl_event_queue_destroy wayland_func_table->mFuncEventQueueDestroy
#define wl_proxy_marshal_flags wayland_func_table->mFuncProxyMarshalFlags
#define wl_proxy_marshal_array_flags                                           \
  wayland_func_table->mFuncProxyMarshalArrayFlags
#define wl_proxy_marshal wayland_func_table->mFuncProxyMarshal
#define wl_proxy_marshal_array wayland_func_table->mFuncProxyMarshalArray
#define wl_proxy_create wayland_func_table->mFuncProxyCreate
#define wl_proxy_create_wrapper wayland_func_table->mFuncProxyCreateWrapper
#define wl_proxy_wrapper_destroy wayland_func_table->mFuncProxyWrapperDestroy
#define wl_proxy_marshal_constructor                                           \
  wayland_func_table->mFuncProxyMarshalConstructor
#define wl_proxy_marshal_constructor_versioned                                 \
  wayland_func_table->mFuncProxyMarshalConstructorVersioned
#define wl_proxy_marshal_array_constructor                                     \
  wayland_func_table->mFuncProxyMarshalArrayConstructor
#define wl_proxy_marshal_array_constructor_versioned                           \
  wayland_func_table->mFuncProxyMarshalArrayConstructorVersioned;
#define wl_proxy_destroy wayland_func_table->mFuncProxyDestroy
#define wl_proxy_add_listener wayland_func_table->mFuncProxyAddListener
#define wl_proxy_get_listener wayland_func_table->mFuncProxyGetListener
#define wl_proxy_add_dispatcher wayland_func_table->mFuncProxyAddDispatcher
#define wl_proxy_set_user_data wayland_func_table->mFuncProxySetUserData
#define wl_proxy_get_user_data wayland_func_table->mFuncProxyGetUserData
#define wl_proxy_get_version wayland_func_table->mFuncProxyGetVersion
#define wl_proxy_get_id wayland_func_table->mFuncProxyGetID
#define wl_proxy_set_tag wayland_func_table->mFuncProxySetTag
#define wl_proxy_get_tag wayland_func_table->mFuncProxyGetTag
#define wl_proxy_get_class wayland_func_table->mFuncProxyGetClass
#define wl_proxy_get_display wayland_func_table->mFuncProxyGetDisplay
#define wl_proxy_set_queue wayland_func_table->mFuncProxySetQueue
#define wl_proxy_get_queue wayland_func_table->mFuncProxyGetQueue
#define wl_event_queue_get_name wayland_func_table->mFuncEventQueueGetName
#define wl_display_connect wayland_func_table->mFuncDisplayConnect
#define wl_display_connect_to_fd wayland_func_table->mFuncDisplayConnectToFd
#define wl_display_disconnect wayland_func_table->mFuncDisplayDisconnect
#define wl_display_get_fd wayland_func_table->mFuncDisplayGetFD
#define wl_display_dispatch wayland_func_table->mFuncDisplayDispatch
#define wl_display_dispatch_queue wayland_func_table->mFuncDisplayDispatchQueue
#define wl_display_dispatch_queue_pending                                      \
  wayland_func_table->mFuncDisplayDispatchQueuePending
#define wl_display_dispatch_pending                                            \
  wayland_func_table->mFuncDisplayDispatchPending
#define wl_display_get_error wayland_func_table->mFuncDisplayGetError
#define wl_display_get_protocol_error                                          \
  wayland_func_table->mFuncDisplayGetProtocolError
#define wl_display_flush wayland_func_table->mFuncDisplayFlush
#define wl_display_roundtrip_queue                                             \
  wayland_func_table->mFuncDisplayRoundtripQueue
#define wl_display_roundtrip wayland_func_table->mFuncDisplayRoundtrip
#define wl_display_create_queue wayland_func_table->mFuncDisplayCreateQueue
#define wl_display_create_queue_with_name                                      \
  wayland_func_table->mFuncDisplayCreateQueueWithName
#define wl_display_prepare_read_queue                                          \
  wayland_func_table->mFuncDisplayPrepareReadQueue
#define wl_display_prepare_read wayland_func_table->mFuncDisplayPrepareRead
#define wl_display_cancel_read wayland_func_table->mFuncDisplayCancelRead
#define wl_display_read_events wayland_func_table->mFuncDisplayReadEvents
#define wl_log_set_handler_client wayland_func_table->mFuncLogSetHandlerClient
#define wl_display_set_max_buffer_size                                         \
  wayland_func_table->mFuncDisplaySetMaxBufferSize
