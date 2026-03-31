#include <assert.h>
#include <dlfcn.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <stdlib.h>
#include <xkbcommon/xkbcommon.h>

#ifdef __cplusplus
extern "C" {
#endif

struct xkb_event;
struct xkb_state_machine;
enum xkb_state_accessibility_flags;
enum xkb_keymap_key_iterator_flags;

struct xkb_rmlvo_builder *(*_xkb_rmlvo_builder_new)(
    struct xkb_context *context, const char *rules, const char *model,
    enum xkb_rmlvo_builder_flags flags) = NULL;

bool (*_xkb_rmlvo_builder_append_layout)(struct xkb_rmlvo_builder *rmlvo,
                                         const char *layout,
                                         const char *variant,
                                         const char *const *options,
                                         size_t options_len) = NULL;

bool (*_xkb_rmlvo_builder_append_option)(struct xkb_rmlvo_builder *rmlvo,
                                         const char *option) = NULL;

struct xkb_rmlvo_builder *(*_xkb_rmlvo_builder_ref)(
    struct xkb_rmlvo_builder *rmlvo) = NULL;

void (*_xkb_rmlvo_builder_unref)(struct xkb_rmlvo_builder *rmlvo) = NULL;

bool (*_xkb_components_names_from_rules)(
    struct xkb_context *context, const struct xkb_rule_names *rmlvo_in,
    struct xkb_rule_names *rmlvo_out,
    struct xkb_component_names *components_out) = NULL;

int (*_xkb_keysym_get_name)(xkb_keysym_t keysym, char *buffer,
                            size_t size) = NULL;

xkb_keysym_t (*_xkb_keysym_from_name)(const char *name,
                                      enum xkb_keysym_flags flags) = NULL;

int (*_xkb_keysym_to_utf8)(xkb_keysym_t keysym, char *buffer,
                           size_t size) = NULL;

uint32_t (*_xkb_keysym_to_utf32)(xkb_keysym_t keysym) = NULL;

xkb_keysym_t (*_xkb_utf32_to_keysym)(uint32_t ucs) = NULL;

xkb_keysym_t (*_xkb_keysym_to_upper)(xkb_keysym_t ks) = NULL;

xkb_keysym_t (*_xkb_keysym_to_lower)(xkb_keysym_t ks) = NULL;

struct xkb_context *(*_xkb_context_new)(enum xkb_context_flags flags) = NULL;

struct xkb_context *(*_xkb_context_ref)(struct xkb_context *context) = NULL;

void (*_xkb_context_unref)(struct xkb_context *context) = NULL;

void (*_xkb_context_set_user_data)(struct xkb_context *context,
                                   void *user_data) = NULL;

void *(*_xkb_context_get_user_data)(struct xkb_context *context) = NULL;

int (*_xkb_context_include_path_append)(struct xkb_context *context,
                                        const char *path) = NULL;

int (*_xkb_context_include_path_append_default)(struct xkb_context *context) =
    NULL;

int (*_xkb_context_include_path_reset_defaults)(struct xkb_context *context) =
    NULL;

void (*_xkb_context_include_path_clear)(struct xkb_context *context) = NULL;

unsigned int (*_xkb_context_num_include_paths)(struct xkb_context *context) =
    NULL;

const char *(*_xkb_context_include_path_get)(struct xkb_context *context,
                                             unsigned int index) = NULL;

void (*_xkb_context_set_log_level)(struct xkb_context *context,
                                   enum xkb_log_level level) = NULL;

enum xkb_log_level (*_xkb_context_get_log_level)(struct xkb_context *context) =
    NULL;

void (*_xkb_context_set_log_verbosity)(struct xkb_context *context,
                                       int verbosity) = NULL;

int (*_xkb_context_get_log_verbosity)(struct xkb_context *context) = NULL;

void (*_xkb_context_set_log_fn)(struct xkb_context *context,
                                void (*log_fn)(struct xkb_context *context,
                                               enum xkb_log_level level,
                                               const char *format,
                                               va_list args)) = NULL;

struct xkb_keymap *(*_xkb_keymap_new_from_rmlvo)(
    const struct xkb_rmlvo_builder *rmlvo, enum xkb_keymap_format format,
    enum xkb_keymap_compile_flags flags) = NULL;

struct xkb_keymap *(*_xkb_keymap_new_from_names)(
    struct xkb_context *context, const struct xkb_rule_names *names,
    enum xkb_keymap_compile_flags flags) = NULL;

struct xkb_keymap *(*_xkb_keymap_new_from_names2)(
    struct xkb_context *context, const struct xkb_rule_names *names,
    enum xkb_keymap_format format, enum xkb_keymap_compile_flags flags) = NULL;

struct xkb_keymap *(*_xkb_keymap_new_from_file)(
    struct xkb_context *context, FILE *file, enum xkb_keymap_format format,
    enum xkb_keymap_compile_flags flags) = NULL;

struct xkb_keymap *(*_xkb_keymap_new_from_string)(
    struct xkb_context *context, const char *string,
    enum xkb_keymap_format format, enum xkb_keymap_compile_flags flags) = NULL;

struct xkb_keymap *(*_xkb_keymap_new_from_buffer)(
    struct xkb_context *context, const char *buffer, size_t length,
    enum xkb_keymap_format format, enum xkb_keymap_compile_flags flags) = NULL;

struct xkb_keymap *(*_xkb_keymap_ref)(struct xkb_keymap *keymap) = NULL;

void (*_xkb_keymap_unref)(struct xkb_keymap *keymap) = NULL;

char *(*_xkb_keymap_get_as_string)(struct xkb_keymap *keymap,
                                   enum xkb_keymap_format format) = NULL;

char *(*_xkb_keymap_get_as_string2)(
    struct xkb_keymap *keymap, enum xkb_keymap_format format,
    enum xkb_keymap_serialize_flags flags) = NULL;

xkb_keycode_t (*_xkb_keymap_min_keycode)(struct xkb_keymap *keymap) = NULL;

xkb_keycode_t (*_xkb_keymap_max_keycode)(struct xkb_keymap *keymap) = NULL;

struct xkb_keymap_key_iterator *(*_xkb_keymap_key_iterator_new)(
    struct xkb_keymap *keymap, enum xkb_keymap_key_iterator_flags flags) = NULL;

void (*_xkb_keymap_key_iterator_destroy)(struct xkb_keymap_key_iterator *iter) =
    NULL;

xkb_keycode_t (*_xkb_keymap_key_iterator_next)(
    struct xkb_keymap_key_iterator *iter) = NULL;

void (*_xkb_keymap_key_for_each)(struct xkb_keymap *keymap,
                                 xkb_keymap_key_iter_t iter, void *data) = NULL;

const char *(*_xkb_keymap_key_get_name)(struct xkb_keymap *keymap,
                                        xkb_keycode_t key) = NULL;

xkb_keycode_t (*_xkb_keymap_key_by_name)(struct xkb_keymap *keymap,
                                         const char *name) = NULL;

xkb_mod_index_t (*_xkb_keymap_num_mods)(struct xkb_keymap *keymap) = NULL;

const char *(*_xkb_keymap_mod_get_name)(struct xkb_keymap *keymap,
                                        xkb_mod_index_t idx) = NULL;

xkb_mod_index_t (*_xkb_keymap_mod_get_index)(struct xkb_keymap *keymap,
                                             const char *name) = NULL;

xkb_mod_mask_t (*_xkb_keymap_mod_get_mask)(struct xkb_keymap *keymap,
                                           const char *name) = NULL;

xkb_mod_mask_t (*_xkb_keymap_mod_get_mask2)(struct xkb_keymap *keymap,
                                            xkb_mod_index_t idx) = NULL;

xkb_layout_index_t (*_xkb_keymap_num_layouts)(struct xkb_keymap *keymap) = NULL;

const char *(*_xkb_keymap_layout_get_name)(struct xkb_keymap *keymap,
                                           xkb_layout_index_t idx) = NULL;

xkb_layout_index_t (*_xkb_keymap_layout_get_index)(struct xkb_keymap *keymap,
                                                   const char *name) = NULL;

xkb_led_index_t (*_xkb_keymap_num_leds)(struct xkb_keymap *keymap) = NULL;

const char *(*_xkb_keymap_led_get_name)(struct xkb_keymap *keymap,
                                        xkb_led_index_t idx) = NULL;

xkb_led_index_t (*_xkb_keymap_led_get_index)(struct xkb_keymap *keymap,
                                             const char *name) = NULL;

xkb_layout_index_t (*_xkb_keymap_num_layouts_for_key)(struct xkb_keymap *keymap,
                                                      xkb_keycode_t key) = NULL;

xkb_level_index_t (*_xkb_keymap_num_levels_for_key)(
    struct xkb_keymap *keymap, xkb_keycode_t key,
    xkb_layout_index_t layout) = NULL;

size_t (*_xkb_keymap_key_get_mods_for_level)(struct xkb_keymap *keymap,
                                             xkb_keycode_t key,
                                             xkb_layout_index_t layout,
                                             xkb_level_index_t level,
                                             xkb_mod_mask_t *masks_out,
                                             size_t masks_size) = NULL;

int (*_xkb_keymap_key_get_syms_by_level)(struct xkb_keymap *keymap,
                                         xkb_keycode_t key,
                                         xkb_layout_index_t layout,
                                         xkb_level_index_t level,
                                         const xkb_keysym_t **syms_out) = NULL;

int (*_xkb_keymap_key_repeats)(struct xkb_keymap *keymap,
                               xkb_keycode_t key) = NULL;

struct xkb_state_machine_options *(*_xkb_state_machine_options_new)(
    struct xkb_context *context) = NULL;

void (*_xkb_state_machine_options_destroy)(
    struct xkb_state_machine_options *options) = NULL;

int (*_xkb_state_machine_options_update_a11y_flags)(
    struct xkb_state_machine_options *options,
    enum xkb_state_accessibility_flags affect,
    enum xkb_state_accessibility_flags flags) = NULL;

enum xkb_event_type (*_xkb_event_get_type)(const struct xkb_event *event) =
    NULL;

xkb_keycode_t (*_xkb_event_get_keycode)(const struct xkb_event *event) = NULL;

enum xkb_state_component (*_xkb_event_get_changed_components)(
    const struct xkb_event *event) = NULL;

enum xkb_keyboard_controls (*_xkb_event_serialize_controls)(
    const struct xkb_event *event, enum xkb_state_component components) = NULL;

xkb_mod_mask_t (*_xkb_event_serialize_mods)(
    const struct xkb_event *event, enum xkb_state_component components) = NULL;

xkb_layout_index_t (*_xkb_event_serialize_layout)(
    const struct xkb_event *event, enum xkb_state_component components) = NULL;

struct xkb_event_iterator *(*_xkb_event_iterator_new)(
    struct xkb_state_machine *sm) = NULL;

void (*_xkb_event_iterator_destroy)(struct xkb_event_iterator *events) = NULL;

const struct xkb_event *(*_xkb_event_iterator_next)(
    struct xkb_event_iterator *events) = NULL;

struct xkb_state_machine *(*_xkb_state_machine_new)(
    struct xkb_keymap *keymap,
    const struct xkb_state_machine_options *options) = NULL;

struct xkb_state_machine *(*_xkb_state_machine_ref)(
    struct xkb_state_machine *sm) = NULL;

void (*_xkb_state_machine_unref)(struct xkb_state_machine *sm) = NULL;

struct xkb_keymap *(*_xkb_state_machine_get_keymap)(
    const struct xkb_state_machine *sm) = NULL;

int (*_xkb_state_machine_update_controls)(
    struct xkb_state_machine *sm, struct xkb_event_iterator *events,
    enum xkb_keyboard_controls affect,
    enum xkb_keyboard_controls controls) = NULL;

int (*_xkb_state_machine_update_key)(struct xkb_state_machine *sm,
                                     struct xkb_event_iterator *events,
                                     xkb_keycode_t key,
                                     enum xkb_key_direction direction) = NULL;

int (*_xkb_state_machine_update_latched_locked)(
    struct xkb_state_machine *sm, struct xkb_event_iterator *events,
    xkb_mod_mask_t affect_latched_mods, xkb_mod_mask_t latched_mods,
    bool affect_latched_layout, int32_t latched_layout,
    xkb_mod_mask_t affect_locked_mods, xkb_mod_mask_t locked_mods,
    bool affect_locked_layout, int32_t locked_layout) = NULL;

struct xkb_state *(*_xkb_state_new)(struct xkb_keymap *keymap) = NULL;

struct xkb_state *(*_xkb_state_ref)(struct xkb_state *state) = NULL;

void (*_xkb_state_unref)(struct xkb_state *state) = NULL;

struct xkb_keymap *(*_xkb_state_get_keymap)(struct xkb_state *state) = NULL;

enum xkb_state_component (*_xkb_state_update_controls)(
    struct xkb_state *state, enum xkb_keyboard_controls affect,
    enum xkb_keyboard_controls controls) = NULL;

enum xkb_state_component (*_xkb_state_update_key)(
    struct xkb_state *state, xkb_keycode_t key,
    enum xkb_key_direction direction) = NULL;

enum xkb_state_component (*_xkb_state_update_from_event)(
    struct xkb_state *state, const struct xkb_event *event) = NULL;

enum xkb_state_component (*_xkb_state_update_latched_locked)(
    struct xkb_state *state, xkb_mod_mask_t affect_latched_mods,
    xkb_mod_mask_t latched_mods, bool affect_latched_layout,
    int32_t latched_layout, xkb_mod_mask_t affect_locked_mods,
    xkb_mod_mask_t locked_mods, bool affect_locked_layout,
    int32_t locked_layout) = NULL;

enum xkb_state_component (*_xkb_state_update_mask)(
    struct xkb_state *state, xkb_mod_mask_t depressed_mods,
    xkb_mod_mask_t latched_mods, xkb_mod_mask_t locked_mods,
    xkb_layout_index_t depressed_layout, xkb_layout_index_t latched_layout,
    xkb_layout_index_t locked_layout) = NULL;

int (*_xkb_state_key_get_syms)(struct xkb_state *state, xkb_keycode_t key,
                               const xkb_keysym_t **syms_out) = NULL;

int (*_xkb_state_key_get_utf8)(struct xkb_state *state, xkb_keycode_t key,
                               char *buffer, size_t size) = NULL;

uint32_t (*_xkb_state_key_get_utf32)(struct xkb_state *state,
                                     xkb_keycode_t key) = NULL;

xkb_keysym_t (*_xkb_state_key_get_one_sym)(struct xkb_state *state,
                                           xkb_keycode_t key) = NULL;

xkb_layout_index_t (*_xkb_state_key_get_layout)(struct xkb_state *state,
                                                xkb_keycode_t key) = NULL;

xkb_level_index_t (*_xkb_state_key_get_level)(struct xkb_state *state,
                                              xkb_keycode_t key,
                                              xkb_layout_index_t layout) = NULL;

enum xkb_keyboard_controls (*_xkb_state_serialize_controls)(
    const struct xkb_state *state, enum xkb_state_component components) = NULL;

xkb_mod_mask_t (*_xkb_state_serialize_mods)(
    struct xkb_state *state, enum xkb_state_component components) = NULL;

xkb_layout_index_t (*_xkb_state_serialize_layout)(
    struct xkb_state *state, enum xkb_state_component components) = NULL;

int (*_xkb_state_mod_name_is_active)(struct xkb_state *state, const char *name,
                                     enum xkb_state_component type) = NULL;

int (*_xkb_state_mod_index_is_active)(struct xkb_state *state,
                                      xkb_mod_index_t idx,
                                      enum xkb_state_component type) = NULL;

xkb_mod_mask_t (*_xkb_state_key_get_consumed_mods2)(
    struct xkb_state *state, xkb_keycode_t key,
    enum xkb_consumed_mode mode) = NULL;

xkb_mod_mask_t (*_xkb_state_key_get_consumed_mods)(struct xkb_state *state,
                                                   xkb_keycode_t key) = NULL;

int (*_xkb_state_mod_index_is_consumed2)(struct xkb_state *state,
                                         xkb_keycode_t key, xkb_mod_index_t idx,
                                         enum xkb_consumed_mode mode) = NULL;

int (*_xkb_state_mod_index_is_consumed)(struct xkb_state *state,
                                        xkb_keycode_t key,
                                        xkb_mod_index_t idx) = NULL;

xkb_mod_mask_t (*_xkb_state_mod_mask_remove_consumed)(
    struct xkb_state *state, xkb_keycode_t key, xkb_mod_mask_t mask) = NULL;

int (*_xkb_state_layout_name_is_active)(struct xkb_state *state,
                                        const char *name,
                                        enum xkb_state_component type) = NULL;

int (*_xkb_state_layout_index_is_active)(struct xkb_state *state,
                                         xkb_layout_index_t idx,
                                         enum xkb_state_component type) = NULL;

int (*_xkb_state_led_name_is_active)(struct xkb_state *state,
                                     const char *name) = NULL;

int (*_xkb_state_led_index_is_active)(struct xkb_state *state,
                                      xkb_led_index_t idx) = NULL;

bool xkb_rmlvo_builder_append_layout(struct xkb_rmlvo_builder *rmlvo,
                                     const char *layout, const char *variant,
                                     const char *const *options,
                                     size_t options_len) {
  assert(_xkb_rmlvo_builder_append_layout &&
         "tried to call xkb_rmlvo_builder_append_layout when there's an "
         "unresolved reference to it");
  return _xkb_rmlvo_builder_append_layout(rmlvo, layout, variant, options,
                                          options_len);
}
bool xkb_rmlvo_builder_append_option(struct xkb_rmlvo_builder *rmlvo,
                                     const char *option) {
  assert(_xkb_rmlvo_builder_append_option &&
         "tried to call xkb_rmlvo_builder_append_option when there's an "
         "unresolved reference to it");
  return _xkb_rmlvo_builder_append_option(rmlvo, option);
}
struct xkb_rmlvo_builder *
xkb_rmlvo_builder_ref(struct xkb_rmlvo_builder *rmlvo) {
  assert(_xkb_rmlvo_builder_ref &&
         "tried to call xkb_rmlvo_builder_ref when there's "
         "an unresolved reference to it");
  return _xkb_rmlvo_builder_ref(rmlvo);
}
void xkb_rmlvo_builder_unref(struct xkb_rmlvo_builder *rmlvo) {
  assert(_xkb_rmlvo_builder_unref &&
         "tried to call xkb_rmlvo_builder_unref when there's an unresolved "
         "reference to it");
  return _xkb_rmlvo_builder_unref(rmlvo);
}
bool xkb_components_names_from_rules(
    struct xkb_context *context, const struct xkb_rule_names *rmlvo_in,
    struct xkb_rule_names *rmlvo_out,
    struct xkb_component_names *components_out) {
  assert(_xkb_components_names_from_rules &&
         "tried to call xkb_components_names_from_rules when there's an "
         "unresolved reference to it");
  return _xkb_components_names_from_rules(context, rmlvo_in, rmlvo_out,
                                          components_out);
}
int xkb_keysym_get_name(xkb_keysym_t keysym, char *buffer, size_t size) {
  assert(_xkb_keysym_get_name && "tried to call xkb_keysym_get_name when "
                                 "there's an unresolved reference to it");
  return _xkb_keysym_get_name(keysym, buffer, size);
}
xkb_keysym_t xkb_keysym_from_name(const char *name,
                                  enum xkb_keysym_flags flags) {
  assert(_xkb_keysym_from_name && "tried to call xkb_keysym_from_name when "
                                  "there's an unresolved reference to it");
  return _xkb_keysym_from_name(name, flags);
}
int xkb_keysym_to_utf8(xkb_keysym_t keysym, char *buffer, size_t size) {
  assert(_xkb_keysym_to_utf8 && "tried to call xkb_keysym_to_utf8 when there's "
                                "an unresolved reference to it");
  return _xkb_keysym_to_utf8(keysym, buffer, size);
}
uint32_t xkb_keysym_to_utf32(xkb_keysym_t keysym) {
  assert(_xkb_keysym_to_utf32 && "tried to call xkb_keysym_to_utf32 when "
                                 "there's an unresolved reference to it");
  return _xkb_keysym_to_utf32(keysym);
}
xkb_keysym_t xkb_utf32_to_keysym(uint32_t ucs) {
  assert(_xkb_utf32_to_keysym && "tried to call xkb_utf32_to_keysym when "
                                 "there's an unresolved reference to it");
  return _xkb_utf32_to_keysym(ucs);
}
xkb_keysym_t xkb_keysym_to_upper(xkb_keysym_t ks) {
  assert(_xkb_keysym_to_upper && "tried to call xkb_keysym_to_upper when "
                                 "there's an unresolved reference to it");
  return _xkb_keysym_to_upper(ks);
}
xkb_keysym_t xkb_keysym_to_lower(xkb_keysym_t ks) {
  assert(_xkb_keysym_to_lower && "tried to call xkb_keysym_to_lower when "
                                 "there's an unresolved reference to it");
  return _xkb_keysym_to_lower(ks);
}
struct xkb_context *xkb_context_new(enum xkb_context_flags flags) {
  assert(_xkb_context_new &&
         "tried to call xkb_context *xkb_context_new when there's an "
         "unresolved reference to it");
  return _xkb_context_new(flags);
}
struct xkb_context *xkb_context_ref(struct xkb_context *context) {
  assert(_xkb_context_ref && "tried to call xkb_context_ref when there's an "
                             "unresolved reference to it");
  return _xkb_context_ref(context);
}
void xkb_context_unref(struct xkb_context *context) {
  assert(_xkb_context_unref && "tried to call xkb_context_unref when there's "
                               "an unresolved reference to it");
  return _xkb_context_unref(context);
}
void xkb_context_set_user_data(struct xkb_context *context, void *user_data) {
  assert(_xkb_context_set_user_data &&
         "tried to call xkb_context_set_user_data when there's an unresolved "
         "reference to it");
  return _xkb_context_set_user_data(context, user_data);
}
void *xkb_context_get_user_data(struct xkb_context *context) {
  assert(_xkb_context_get_user_data &&
         "tried to call xkb_context_get_user_data when there's an unresolved "
         "reference to it");
  return _xkb_context_get_user_data(context);
}
int xkb_context_include_path_append(struct xkb_context *context,
                                    const char *path) {
  assert(_xkb_context_include_path_append &&
         "tried to call xkb_context_include_path_append when there's an "
         "unresolved reference to it");
  return _xkb_context_include_path_append(context, path);
}
int xkb_context_include_path_append_default(struct xkb_context *context) {
  assert(_xkb_context_include_path_append_default &&
         "tried to call xkb_context_include_path_append_default when there's "
         "an unresolved reference to it");
  return _xkb_context_include_path_append_default(context);
}
int xkb_context_include_path_reset_defaults(struct xkb_context *context) {
  assert(_xkb_context_include_path_reset_defaults &&
         "tried to call xkb_context_include_path_reset_defaults when there's "
         "an unresolved reference to it");
  return _xkb_context_include_path_reset_defaults(context);
}
void xkb_context_include_path_clear(struct xkb_context *context) {
  assert(_xkb_context_include_path_clear &&
         "tried to call xkb_context_include_path_clear when there's an "
         "unresolved reference to it");
  return _xkb_context_include_path_clear(context);
}

void xkb_context_set_log_level(struct xkb_context *context,
                               enum xkb_log_level level) {
  assert(_xkb_context_set_log_level &&
         "tried to call xkb_context_set_log_level when there's an unresolved "
         "reference to it");
  return _xkb_context_set_log_level(context, level);
}
enum xkb_log_level xkb_context_get_log_level(struct xkb_context *context) {
  assert(_xkb_context_get_log_level &&
         "tried to call  xkb_context_get_log_level when there's "
         "an unresolved reference to it");
  return _xkb_context_get_log_level(context);
}
void xkb_context_set_log_verbosity(struct xkb_context *context, int verbosity) {
  assert(_xkb_context_set_log_verbosity &&
         "tried to call xkb_context_set_log_verbosity when there's an "
         "unresolved reference to it");
  return _xkb_context_set_log_verbosity(context, verbosity);
}
int xkb_context_get_log_verbosity(struct xkb_context *context) {
  assert(_xkb_context_get_log_verbosity &&
         "tried to call xkb_context_get_log_verbosity when there's an "
         "unresolved reference to it");
  return _xkb_context_get_log_verbosity(context);
}
void xkb_context_set_log_fn(struct xkb_context *context,
                            void (*log_fn)(struct xkb_context *context,
                                           enum xkb_log_level level,
                                           const char *format, va_list args)) {
  assert(_xkb_context_set_log_fn && "tried to call xkb_context_set_log_fn when "
                                    "there's an unresolved reference to it");
  return _xkb_context_set_log_fn(context, log_fn);
}
struct xkb_keymap *
xkb_keymap_new_from_rmlvo(const struct xkb_rmlvo_builder *rmlvo,
                          enum xkb_keymap_format format,
                          enum xkb_keymap_compile_flags flags) {
  assert(_xkb_keymap_new_from_rmlvo &&
         "tried to call xkb_keymap_new_from_rmlvo when there's an "
         "unresolved reference to it");
  return _xkb_keymap_new_from_rmlvo(rmlvo, format, flags);
}
struct xkb_keymap *
xkb_keymap_new_from_names(struct xkb_context *context,
                          const struct xkb_rule_names *names,
                          enum xkb_keymap_compile_flags flags) {
  assert(_xkb_keymap_new_from_names &&
         "tried to call xkb_keymap_new_from_names when there's an "
         "unresolved reference to it");
  return _xkb_keymap_new_from_names(context, names, flags);
}
struct xkb_keymap *xkb_keymap_new_from_names2(
    struct xkb_context *context, const struct xkb_rule_names *names,
    enum xkb_keymap_format format, enum xkb_keymap_compile_flags flags) {
  assert(_xkb_keymap_new_from_names2 &&
         "tried to call xkb_keymap_new_from_names2 when there's an "
         "unresolved reference to it");
  return _xkb_keymap_new_from_names2(context, names, format, flags);
}
struct xkb_keymap *
xkb_keymap_new_from_file(struct xkb_context *context, FILE *file,
                         enum xkb_keymap_format format,
                         enum xkb_keymap_compile_flags flags) {
  assert(_xkb_keymap_new_from_file &&
         "tried to call xkb_keymap *xkb_keymap_new_from_file when there's an "
         "unresolved reference to it");
  return _xkb_keymap_new_from_file(context, file, format, flags);
}
struct xkb_keymap *
xkb_keymap_new_from_string(struct xkb_context *context, const char *string,
                           enum xkb_keymap_format format,
                           enum xkb_keymap_compile_flags flags) {
  assert(_xkb_keymap_new_from_string &&
         "tried to call xkb_keymap *xkb_keymap_new_from_string when there's an "
         "unresolved reference to it");
  return _xkb_keymap_new_from_string(context, string, format, flags);
}
struct xkb_keymap *
xkb_keymap_new_from_buffer(struct xkb_context *context, const char *buffer,
                           size_t length, enum xkb_keymap_format format,
                           enum xkb_keymap_compile_flags flags) {
  assert(_xkb_keymap_new_from_buffer &&
         "tried to call xkb_keymap *xkb_keymap_new_from_buffer when there's an "
         "unresolved reference to it");
  return _xkb_keymap_new_from_buffer(context, buffer, length, format, flags);
}
struct xkb_keymap *xkb_keymap_ref(struct xkb_keymap *keymap) {
  assert(_xkb_keymap_ref &&
         "tried to call xkb_keymap *xkb_keymap_ref when there's an unresolved "
         "reference to it");
  return _xkb_keymap_ref(keymap);
}
void xkb_keymap_unref(struct xkb_keymap *keymap) {
  assert(_xkb_keymap_unref && "tried to call xkb_keymap_unref when there's an "
                              "unresolved reference to it");
  return _xkb_keymap_unref(keymap);
}
char *xkb_keymap_get_as_string(struct xkb_keymap *keymap,
                               enum xkb_keymap_format format) {
  assert(_xkb_keymap_get_as_string &&
         "tried to call xkb_keymap_get_as_string when there's an unresolved "
         "reference to it");
  return _xkb_keymap_get_as_string(keymap, format);
}
// char *xkb_keymap_get_as_string2(struct xkb_keymap *keymap,
//                                 enum xkb_keymap_format format,
//                                 enum xkb_keymap_serialize_flags flags) {
//   assert(_xkb_keymap_get_as_string2 &&
//          "tried to call xkb_keymap_get_as_string2 when there's an unresolved
//          " "reference to it");
//   return _xkb_keymap_get_as_string2(keymap, format, flags);
// }
xkb_keycode_t xkb_keymap_min_keycode(struct xkb_keymap *keymap) {
  assert(_xkb_keymap_min_keycode && "tried to call xkb_keymap_min_keycode when "
                                    "there's an unresolved reference to it");
  return _xkb_keymap_min_keycode(keymap);
}
xkb_keycode_t xkb_keymap_max_keycode(struct xkb_keymap *keymap) {
  assert(_xkb_keymap_max_keycode && "tried to call xkb_keymap_max_keycode when "
                                    "there's an unresolved reference to it");
  return _xkb_keymap_max_keycode(keymap);
}
// struct xkb_keymap_key_iterator *
// xkb_keymap_key_iterator_new(struct xkb_keymap *keymap,
//                             enum xkb_keymap_key_iterator_flags flags) {
//   assert(_xkb_keymap_key_iterator_new &&
//          "tried to call xkb_keymap_key_iterator *xkb_keymap_key_iterator_new
//          " "when there's an unresolved reference to it");
//   xkb_keymap_key_iterator_new(keymap, flags);
// }
void xkb_keymap_key_iterator_destroy(struct xkb_keymap_key_iterator *iter) {
  assert(_xkb_keymap_key_iterator_destroy &&
         "tried to call xkb_keymap_key_iterator_destroy when there's an "
         "unresolved reference to it");
  return _xkb_keymap_key_iterator_destroy(iter);
}

void xkb_keymap_key_for_each(struct xkb_keymap *keymap,
                             xkb_keymap_key_iter_t iter, void *data) {
  assert(_xkb_keymap_key_for_each &&
         "tried to call xkb_keymap_key_for_each when there's an unresolved "
         "reference to it");
  return _xkb_keymap_key_for_each(keymap, iter, data);
}

xkb_keycode_t xkb_keymap_key_by_name(struct xkb_keymap *keymap,
                                     const char *name) {
  assert(_xkb_keymap_key_by_name &&
         "tried to call  xkb_keymap_key_by_name when there's an "
         "unresolved reference to it");
  return _xkb_keymap_key_by_name(keymap, name);
}
xkb_mod_index_t xkb_keymap_num_mods(struct xkb_keymap *keymap) {
  assert(_xkb_keymap_num_mods && "tried to call xkb_keymap_num_mods when "
                                 "there's an unresolved reference to it");
  return _xkb_keymap_num_mods(keymap);
}

xkb_mod_index_t xkb_keymap_mod_get_index(struct xkb_keymap *keymap,
                                         const char *name) {
  assert(_xkb_keymap_mod_get_index &&
         "tried to call  xkb_keymap_mod_get_index when there's "
         "an unresolved reference to it");
  return _xkb_keymap_mod_get_index(keymap, name);
}
xkb_mod_mask_t xkb_keymap_mod_get_mask(struct xkb_keymap *keymap,
                                       const char *name) {
  assert(_xkb_keymap_mod_get_mask &&
         "tried to call xkb_keymap_mod_get_mask when there's an unresolved "
         "reference to it");
  return _xkb_keymap_mod_get_mask(keymap, name);
}
xkb_mod_mask_t xkb_keymap_mod_get_mask2(struct xkb_keymap *keymap,
                                        xkb_mod_index_t idx) {
  assert(_xkb_keymap_mod_get_mask2 &&
         "tried to call xkb_keymap_mod_get_mask2 when there's an unresolved "
         "reference to it");
  return _xkb_keymap_mod_get_mask2(keymap, idx);
}
xkb_layout_index_t xkb_keymap_num_layouts(struct xkb_keymap *keymap) {
  assert(_xkb_keymap_num_layouts && "tried to call xkb_keymap_num_layouts when "
                                    "there's an unresolved reference to it");
  return _xkb_keymap_num_layouts(keymap);
}

xkb_layout_index_t xkb_keymap_layout_get_index(struct xkb_keymap *keymap,
                                               const char *name) {
  assert(_xkb_keymap_layout_get_index &&
         "tried to call  xkb_keymap_layout_get_index when "
         "there's an unresolved reference to it");
  return _xkb_keymap_layout_get_index(keymap, name);
}
xkb_led_index_t xkb_keymap_num_leds(struct xkb_keymap *keymap) {
  assert(_xkb_keymap_num_leds && "tried to call xkb_keymap_num_leds when "
                                 "there's an unresolved reference to it");
  return _xkb_keymap_num_leds(keymap);
}

xkb_led_index_t xkb_keymap_led_get_index(struct xkb_keymap *keymap,
                                         const char *name) {
  assert(_xkb_keymap_led_get_index &&
         "tried to call  xkb_keymap_led_get_index when there's "
         "an unresolved reference to it");
  return _xkb_keymap_led_get_index(keymap, name);
}
xkb_layout_index_t xkb_keymap_num_layouts_for_key(struct xkb_keymap *keymap,
                                                  xkb_keycode_t key) {
  assert(_xkb_keymap_num_layouts_for_key &&
         "tried to call xkb_keymap_num_layouts_for_key when there's an "
         "unresolved reference to it");
  return _xkb_keymap_num_layouts_for_key(keymap, key);
}
xkb_level_index_t xkb_keymap_num_levels_for_key(struct xkb_keymap *keymap,
                                                xkb_keycode_t key,
                                                xkb_layout_index_t layout) {
  assert(_xkb_keymap_num_levels_for_key &&
         "tried to call xkb_keymap_num_levels_for_key when there's an "
         "unresolved reference to it");
  return _xkb_keymap_num_levels_for_key(keymap, key, layout);
}
size_t xkb_keymap_key_get_mods_for_level(
    struct xkb_keymap *keymap, xkb_keycode_t key, xkb_layout_index_t layout,
    xkb_level_index_t level, xkb_mod_mask_t *masks_out, size_t masks_size) {
  assert(_xkb_keymap_key_get_mods_for_level &&
         "tried to call xkb_keymap_key_get_mods_for_level when there's an "
         "unresolved reference to it");
  return _xkb_keymap_key_get_mods_for_level(keymap, key, layout, level,
                                            masks_out, masks_size);
}
int xkb_keymap_key_get_syms_by_level(struct xkb_keymap *keymap,
                                     xkb_keycode_t key,
                                     xkb_layout_index_t layout,
                                     xkb_level_index_t level,
                                     const xkb_keysym_t **syms_out) {
  assert(_xkb_keymap_key_get_syms_by_level &&
         "tried to call xkb_keymap_key_get_syms_by_level when there's an "
         "unresolved reference to it");
  return _xkb_keymap_key_get_syms_by_level(keymap, key, layout, level,
                                           syms_out);
}
int xkb_keymap_key_repeats(struct xkb_keymap *keymap, xkb_keycode_t key) {
  assert(_xkb_keymap_key_repeats && "tried to call xkb_keymap_key_repeats when "
                                    "there's an unresolved reference to it");
  return _xkb_keymap_key_repeats(keymap, key);
}
struct xkb_state_machine_options *
xkb_state_machine_options_new(struct xkb_context *context) {
  assert(
      _xkb_state_machine_options_new &&
      "tried to call xkb_state_machine_options *xkb_state_machine_options_new "
      "when there's an unresolved reference to it");
  return _xkb_state_machine_options_new(context);
}
void xkb_state_machine_options_destroy(
    struct xkb_state_machine_options *options) {
  assert(_xkb_state_machine_options_destroy &&
         "tried to call xkb_state_machine_options_destroy when there's an "
         "unresolved reference to it");
  return _xkb_state_machine_options_destroy(options);
}
// int xkb_state_machine_options_update_a11y_flags(
//     struct xkb_state_machine_options *options,
//     enum xkb_state_accessibility_flags affect,
//     enum xkb_state_accessibility_flags flags) {
//   assert(_xkb_state_machine_options_update_a11y_flags &&
//          "tried to call xkb_state_machine_options_update_a11y_flags when "
//          "there's an unresolved reference to it");
//   return _xkb_state_machine_options_update_a11y_flags(options, affect,
//   flags);
// }
// enum xkb_event_type xkb_event_get_type(const struct xkb_event *event) {
//   assert(_xkb_event_get_type &&
//          "tried to call  xkb_event_get_type when there's an "
//          "unresolved reference to it");
//   return _xkb_event_get_type(event);
// }
xkb_keycode_t xkb_event_get_keycode(const struct xkb_event *event) {
  assert(_xkb_event_get_keycode && "tried to call xkb_event_get_keycode when "
                                   "there's an unresolved reference to it");
  return _xkb_event_get_keycode(event);
}
enum xkb_state_component
xkb_event_get_changed_components(const struct xkb_event *event) {
  assert(_xkb_event_get_changed_components &&
         "tried to call xkb_event_get_changed_components "
         "when there's an unresolved reference to it");
  return _xkb_event_get_changed_components(event);
}
// enum xkb_keyboard_controls
// xkb_event_serialize_controls(const struct xkb_event *event,
//                              enum xkb_state_component components) {
//   assert(_xkb_event_serialize_controls &&
//          "tried to call xkb_event_serialize_controls when "
//          "there's an unresolved reference to it");
//   return _xkb_event_serialize_controls(event, components);
// }
// xkb_mod_mask_t xkb_event_serialize_mods(const struct xkb_event *event,
//                                         enum xkb_state_component components)
//                                         {
//   assert(_xkb_event_serialize_mods &&
//          "tried to call xkb_event_serialize_mods when there's an unresolved "
//          "reference to it");
//   return _xkb_event_serialize_mods(event, components);
// }

struct xkb_event_iterator *
xkb_event_iterator_new(struct xkb_state_machine *sm) {
  assert(_xkb_event_iterator_new &&
         "tried to call xkb_event_iterator *xkb_event_iterator_new when "
         "there's an unresolved reference to it");
  return _xkb_event_iterator_new(sm);
}
void xkb_event_iterator_destroy(struct xkb_event_iterator *events) {
  assert(_xkb_event_iterator_destroy &&
         "tried to call xkb_event_iterator_destroy when there's an unresolved "
         "reference to it");
  return _xkb_event_iterator_destroy(events);
}

struct xkb_state_machine *
xkb_state_machine_new(struct xkb_keymap *keymap,
                      const struct xkb_state_machine_options *options) {
  assert(_xkb_state_machine_new &&
         "tried to call xkb_state_machine *xkb_state_machine_new when there's "
         "an unresolved reference to it");
  return _xkb_state_machine_new(keymap, options);
}
struct xkb_state_machine *xkb_state_machine_ref(struct xkb_state_machine *sm) {
  assert(_xkb_state_machine_ref &&
         "tried to call xkb_state_machine *xkb_state_machine_ref when there's "
         "an unresolved reference to it");
  return _xkb_state_machine_ref(sm);
}
void xkb_state_machine_unref(struct xkb_state_machine *sm) {
  assert(_xkb_state_machine_unref &&
         "tried to call xkb_state_machine_unref when there's an unresolved "
         "reference to it");
  return _xkb_state_machine_unref(sm);
}
struct xkb_keymap *
xkb_state_machine_get_keymap(const struct xkb_state_machine *sm) {
  assert(_xkb_state_machine_get_keymap &&
         "tried to call xkb_keymap *xkb_state_machine_get_keymap when there's "
         "an unresolved reference to it");
  return _xkb_state_machine_get_keymap(sm);
}
// int xkb_state_machine_update_controls(struct xkb_state_machine *sm,
//                                       struct xkb_event_iterator *events,
//                                       enum xkb_keyboard_controls affect,
//                                       enum xkb_keyboard_controls controls) {
//   assert(_xkb_state_machine_update_controls &&
//          "tried to call xkb_state_machine_update_controls when there's an "
//          "unresolved reference to it");
//   return _xkb_state_machine_update_controls(sm, events, affect, controls);
// }
int xkb_state_machine_update_key(struct xkb_state_machine *sm,
                                 struct xkb_event_iterator *events,
                                 xkb_keycode_t key,
                                 enum xkb_key_direction direction) {
  assert(_xkb_state_machine_update_key &&
         "tried to call xkb_state_machine_update_key when there's an "
         "unresolved reference to it");
  return _xkb_state_machine_update_key(sm, events, key, direction);
}
int xkb_state_machine_update_latched_locked(
    struct xkb_state_machine *sm, struct xkb_event_iterator *events,
    xkb_mod_mask_t affect_latched_mods, xkb_mod_mask_t latched_mods,
    bool affect_latched_layout, int32_t latched_layout,
    xkb_mod_mask_t affect_locked_mods, xkb_mod_mask_t locked_mods,
    bool affect_locked_layout, int32_t locked_layout) {
  assert(_xkb_state_machine_update_latched_locked &&
         "tried to call xkb_state_machine_update_latched_locked when there's "
         "an unresolved reference to it");
  return _xkb_state_machine_update_latched_locked(
      sm, events, affect_latched_mods, latched_mods, affect_latched_layout,
      latched_layout, affect_locked_mods, locked_mods, affect_locked_layout,
      locked_layout);
}
struct xkb_state *xkb_state_new(struct xkb_keymap *keymap) {
  assert(_xkb_state_new &&
         "tried to call xkb_state *xkb_state_new when there's an unresolved "
         "reference to it");
  return _xkb_state_new(keymap);
}
struct xkb_state *xkb_state_ref(struct xkb_state *state) {
  assert(_xkb_state_ref &&
         "tried to call xkb_state *xkb_state_ref when there's an unresolved "
         "reference to it");
  return _xkb_state_ref(state);
}
void xkb_state_unref(struct xkb_state *state) {
  assert(_xkb_state_unref && "tried to call xkb_state_unref when there's an "
                             "unresolved reference to it");
  return _xkb_state_unref(state);
}
struct xkb_keymap *xkb_state_get_keymap(struct xkb_state *state) {
  assert(_xkb_state_get_keymap &&
         "tried to call xkb_keymap *xkb_state_get_keymap when there's an "
         "unresolved reference to it");
  return _xkb_state_get_keymap(state);
}
// enum xkb_state_component
// xkb_state_update_controls(struct xkb_state *state,
//                           enum xkb_keyboard_controls affect,
//                           enum xkb_keyboard_controls controls) {
//   assert(_xkb_state_update_controls &&
//          "tried to call xkb_state_update_controls when "
//          "there's an unresolved reference to it");
//   return _xkb_state_update_controls(state, affect, controls);
// }
enum xkb_state_component
xkb_state_update_key(struct xkb_state *state, xkb_keycode_t key,
                     enum xkb_key_direction direction) {
  assert(_xkb_state_update_key &&
         "tried to call  xkb_state_update_key when there's "
         "an unresolved reference to it");
  return _xkb_state_update_key(state, key, direction);
}
enum xkb_state_component
xkb_state_update_from_event(struct xkb_state *state,
                            const struct xkb_event *event) {
  assert(_xkb_state_update_from_event &&
         "tried to call xkb_state_update_from_event when "
         "there's an unresolved reference to it");
  return _xkb_state_update_from_event(state, event);
}
enum xkb_state_component xkb_state_update_latched_locked(
    struct xkb_state *state, xkb_mod_mask_t affect_latched_mods,
    xkb_mod_mask_t latched_mods, bool affect_latched_layout,
    int32_t latched_layout, xkb_mod_mask_t affect_locked_mods,
    xkb_mod_mask_t locked_mods, bool affect_locked_layout,
    int32_t locked_layout) {
  assert(_xkb_state_update_latched_locked &&
         "tried to call xkb_state_component xkb_state_update_latched_locked "
         "when there's an unresolved reference to it");
  return _xkb_state_update_latched_locked(
      state, affect_latched_mods, latched_mods, affect_latched_layout,
      latched_layout, affect_locked_mods, locked_mods, affect_locked_layout,
      locked_layout);
}
enum xkb_state_component
xkb_state_update_mask(struct xkb_state *state, xkb_mod_mask_t depressed_mods,
                      xkb_mod_mask_t latched_mods, xkb_mod_mask_t locked_mods,
                      xkb_layout_index_t depressed_layout,
                      xkb_layout_index_t latched_layout,
                      xkb_layout_index_t locked_layout) {
  assert(_xkb_state_update_mask &&
         "tried to call xkb_state_componentxkb_state_update_mask when there's "
         "an unresolved reference to it");
  return _xkb_state_update_mask(state, depressed_mods, latched_mods,
                                locked_mods, depressed_layout, latched_layout,
                                locked_layout);
}
int xkb_state_key_get_syms(struct xkb_state *state, xkb_keycode_t key,
                           const xkb_keysym_t **syms_out) {
  assert(_xkb_state_key_get_syms && "tried to call xkb_state_key_get_syms when "
                                    "there's an unresolved reference to it");
  return _xkb_state_key_get_syms(state, key, syms_out);
}
int xkb_state_key_get_utf8(struct xkb_state *state, xkb_keycode_t key,
                           char *buffer, size_t size) {
  assert(_xkb_state_key_get_utf8 && "tried to call xkb_state_key_get_utf8 when "
                                    "there's an unresolved reference to it");
  return _xkb_state_key_get_utf8(state, key, buffer, size);
}
uint32_t xkb_state_key_get_utf32(struct xkb_state *state, xkb_keycode_t key) {
  assert(_xkb_state_key_get_utf32 &&
         "tried to call xkb_state_key_get_utf32 when there's an unresolved "
         "reference to it");
  return _xkb_state_key_get_utf32(state, key);
}
xkb_keysym_t xkb_state_key_get_one_sym(struct xkb_state *state,
                                       xkb_keycode_t key) {
  assert(_xkb_state_key_get_one_sym &&
         "tried to call xkb_state_key_get_one_sym when there's an unresolved "
         "reference to it");
  return _xkb_state_key_get_one_sym(state, key);
}
xkb_layout_index_t xkb_state_key_get_layout(struct xkb_state *state,
                                            xkb_keycode_t key) {
  assert(_xkb_state_key_get_layout &&
         "tried to call xkb_state_key_get_layout when there's an unresolved "
         "reference to it");
  return _xkb_state_key_get_layout(state, key);
}
xkb_level_index_t xkb_state_key_get_level(struct xkb_state *state,
                                          xkb_keycode_t key,
                                          xkb_layout_index_t layout) {
  assert(_xkb_state_key_get_level &&
         "tried to call xkb_state_key_get_level when there's an unresolved "
         "reference to it");
  return _xkb_state_key_get_level(state, key, layout);
}
// enum xkb_keyboard_controls
// xkb_state_serialize_controls(const struct xkb_state *state,
//                              enum xkb_state_component components) {
//   assert(_xkb_state_serialize_controls &&
//          "tried to call xkb_state_serialize_controls when "
//          "there's an unresolved reference to it");
//   return _xkb_state_serialize_controls(state, components);
// }
xkb_mod_mask_t xkb_state_serialize_mods(struct xkb_state *state,
                                        enum xkb_state_component components) {
  assert(_xkb_state_serialize_mods &&
         "tried to call xkb_state_serialize_mods when there's an unresolved "
         "reference to it");
  return _xkb_state_serialize_mods(state, components);
}
xkb_layout_index_t
xkb_state_serialize_layout(struct xkb_state *state,
                           enum xkb_state_component components) {
  assert(_xkb_state_serialize_layout &&
         "tried to call xkb_state_serialize_layout when there's an unresolved "
         "reference to it");
  return _xkb_state_serialize_layout(state, components);
}
int xkb_state_mod_name_is_active(struct xkb_state *state, const char *name,
                                 enum xkb_state_component type) {
  assert(_xkb_state_mod_name_is_active &&
         "tried to call xkb_state_mod_name_is_active when there's an "
         "unresolved reference to it");
  return _xkb_state_mod_name_is_active(state, name, type);
}
int xkb_state_mod_index_is_active(struct xkb_state *state, xkb_mod_index_t idx,
                                  enum xkb_state_component type) {
  assert(_xkb_state_mod_index_is_active &&
         "tried to call xkb_state_mod_index_is_active when there's an "
         "unresolved reference to it");
  return _xkb_state_mod_index_is_active(state, idx, type);
}
xkb_mod_mask_t xkb_state_key_get_consumed_mods2(struct xkb_state *state,
                                                xkb_keycode_t key,
                                                enum xkb_consumed_mode mode) {
  assert(_xkb_state_key_get_consumed_mods2 &&
         "tried to call xkb_state_key_get_consumed_mods2 when there's an "
         "unresolved reference to it");
  return _xkb_state_key_get_consumed_mods2(state, key, mode);
}
xkb_mod_mask_t xkb_state_key_get_consumed_mods(struct xkb_state *state,
                                               xkb_keycode_t key) {
  assert(_xkb_state_key_get_consumed_mods &&
         "tried to call xkb_state_key_get_consumed_mods when there's an "
         "unresolved reference to it");
  return _xkb_state_key_get_consumed_mods(state, key);
}
int xkb_state_mod_index_is_consumed2(struct xkb_state *state, xkb_keycode_t key,
                                     xkb_mod_index_t idx,
                                     enum xkb_consumed_mode mode) {
  assert(_xkb_state_mod_index_is_consumed2 &&
         "tried to call xkb_state_mod_index_is_consumed2 when there's an "
         "unresolved reference to it");
  return _xkb_state_mod_index_is_consumed2(state, key, idx, mode);
}
int xkb_state_mod_index_is_consumed(struct xkb_state *state, xkb_keycode_t key,
                                    xkb_mod_index_t idx) {
  assert(_xkb_state_mod_index_is_consumed &&
         "tried to call xkb_state_mod_index_is_consumed when there's an "
         "unresolved reference to it");
  return _xkb_state_mod_index_is_consumed(state, key, idx);
}
xkb_mod_mask_t xkb_state_mod_mask_remove_consumed(struct xkb_state *state,
                                                  xkb_keycode_t key,
                                                  xkb_mod_mask_t mask) {
  assert(_xkb_state_mod_mask_remove_consumed &&
         "tried to call xkb_state_mod_mask_remove_consumed when there's an "
         "unresolved reference to it");
  return _xkb_state_mod_mask_remove_consumed(state, key, mask);
}
int xkb_state_layout_name_is_active(struct xkb_state *state, const char *name,
                                    enum xkb_state_component type) {
  assert(_xkb_state_layout_name_is_active &&
         "tried to call xkb_state_layout_name_is_active when there's an "
         "unresolved reference to it");
  return _xkb_state_layout_name_is_active(state, name, type);
}
int xkb_state_layout_index_is_active(struct xkb_state *state,
                                     xkb_layout_index_t idx,
                                     enum xkb_state_component type) {
  assert(_xkb_state_layout_index_is_active &&
         "tried to call xkb_state_layout_index_is_active when there's an "
         "unresolved reference to it");
  return _xkb_state_layout_index_is_active(state, idx, type);
}
int xkb_state_led_name_is_active(struct xkb_state *state, const char *name) {
  assert(_xkb_state_led_name_is_active &&
         "tried to call xkb_state_led_name_is_active when there's an "
         "unresolved reference to it");
  return _xkb_state_led_name_is_active(state, name);
}
int xkb_state_led_index_is_active(struct xkb_state *state,
                                  xkb_led_index_t idx) {
  assert(_xkb_state_led_index_is_active &&
         "tried to call xkb_state_led_index_is_active when there's an "
         "unresolved reference to it");
  return _xkb_state_led_index_is_active(state, idx);
}
static void *xkb_library = NULL;
static bool _has_xkb = false;

void xkb_library_setup() {
  if (xkb_library != NULL) {
    return;
  }
  xkb_library = dlopen("libxkbcommon.so", RTLD_LAZY | RTLD_GLOBAL);
  if (!xkb_library) {
    printf("libxkbcommon.so not found.");
    return;
  }

  bool libloading_debug = getenv("DEBUG_LIBLOADING") != NULL;

#define LIBLOAD(x)                                                             \
  do {                                                                         \
    if (libloading_debug) {                                                    \
      printf(#x "...");                                                        \
    }                                                                          \
    _##x = dlsym(xkb_library, #x);                                             \
    if (libloading_debug) {                                                    \
      if (!_##x) {                                                             \
        printf("not found\n");                                                 \
      } else {                                                                 \
        printf("found\n");                                                     \
      }                                                                        \
    };                                                                         \
  } while (0)

  LIBLOAD(xkb_rmlvo_builder_new);
  LIBLOAD(xkb_rmlvo_builder_append_layout);
  LIBLOAD(xkb_rmlvo_builder_append_option);
  LIBLOAD(xkb_rmlvo_builder_ref);
  LIBLOAD(xkb_rmlvo_builder_unref);
  LIBLOAD(xkb_components_names_from_rules);
  LIBLOAD(xkb_keysym_get_name);
  LIBLOAD(xkb_keysym_from_name);
  LIBLOAD(xkb_keysym_to_utf8);
  LIBLOAD(xkb_keysym_to_utf32);
  LIBLOAD(xkb_utf32_to_keysym);
  LIBLOAD(xkb_keysym_to_upper);
  LIBLOAD(xkb_keysym_to_lower);
  LIBLOAD(xkb_context_new);
  LIBLOAD(xkb_context_ref);
  LIBLOAD(xkb_context_unref);
  LIBLOAD(xkb_context_set_user_data);
  LIBLOAD(xkb_context_get_user_data);
  LIBLOAD(xkb_context_include_path_append);
  LIBLOAD(xkb_context_include_path_append_default);
  LIBLOAD(xkb_context_include_path_reset_defaults);
  LIBLOAD(xkb_context_include_path_clear);
  LIBLOAD(xkb_context_num_include_paths);
  LIBLOAD(xkb_context_include_path_get);
  LIBLOAD(xkb_context_set_log_level);
  LIBLOAD(xkb_context_get_log_level);
  LIBLOAD(xkb_context_set_log_verbosity);
  LIBLOAD(xkb_context_get_log_verbosity);
  LIBLOAD(xkb_context_set_log_fn);
  LIBLOAD(xkb_keymap_new_from_rmlvo);
  LIBLOAD(xkb_keymap_new_from_names);
  LIBLOAD(xkb_keymap_new_from_names2);
  LIBLOAD(xkb_keymap_new_from_file);
  LIBLOAD(xkb_keymap_new_from_string);
  LIBLOAD(xkb_keymap_new_from_buffer);
  LIBLOAD(xkb_keymap_ref);
  LIBLOAD(xkb_keymap_unref);
  LIBLOAD(xkb_keymap_get_as_string);
  LIBLOAD(xkb_keymap_get_as_string2);
  LIBLOAD(xkb_keymap_min_keycode);
  LIBLOAD(xkb_keymap_max_keycode);
  LIBLOAD(xkb_keymap_key_iterator_new);
  LIBLOAD(xkb_keymap_key_iterator_destroy);
  LIBLOAD(xkb_keymap_key_iterator_next);
  LIBLOAD(xkb_keymap_key_for_each);
  LIBLOAD(xkb_keymap_key_get_name);
  LIBLOAD(xkb_keymap_key_by_name);
  LIBLOAD(xkb_keymap_num_mods);
  LIBLOAD(xkb_keymap_mod_get_name);
  LIBLOAD(xkb_keymap_mod_get_index);
  LIBLOAD(xkb_keymap_mod_get_mask);
  LIBLOAD(xkb_keymap_mod_get_mask2);
  LIBLOAD(xkb_keymap_num_layouts);
  LIBLOAD(xkb_keymap_layout_get_name);
  LIBLOAD(xkb_keymap_layout_get_index);
  LIBLOAD(xkb_keymap_num_leds);
  LIBLOAD(xkb_keymap_led_get_name);
  LIBLOAD(xkb_keymap_led_get_index);
  LIBLOAD(xkb_keymap_num_layouts_for_key);
  LIBLOAD(xkb_keymap_num_levels_for_key);
  LIBLOAD(xkb_keymap_key_get_mods_for_level);
  LIBLOAD(xkb_keymap_key_get_syms_by_level);
  LIBLOAD(xkb_keymap_key_repeats);
  LIBLOAD(xkb_state_machine_options_new);
  LIBLOAD(xkb_state_machine_options_destroy);
  LIBLOAD(xkb_state_machine_options_update_a11y_flags);
  LIBLOAD(xkb_event_get_type);
  LIBLOAD(xkb_event_get_keycode);
  LIBLOAD(xkb_event_get_changed_components);
  LIBLOAD(xkb_event_serialize_controls);
  LIBLOAD(xkb_event_serialize_mods);
  LIBLOAD(xkb_event_serialize_layout);
  LIBLOAD(xkb_event_iterator_new);
  LIBLOAD(xkb_event_iterator_destroy);
  LIBLOAD(xkb_event_iterator_next);
  LIBLOAD(xkb_state_machine_new);
  LIBLOAD(xkb_state_machine_ref);
  LIBLOAD(xkb_state_machine_unref);
  LIBLOAD(xkb_state_machine_get_keymap);
  LIBLOAD(xkb_state_machine_update_controls);
  LIBLOAD(xkb_state_machine_update_key);
  LIBLOAD(xkb_state_machine_update_latched_locked);
  LIBLOAD(xkb_state_new);
  LIBLOAD(xkb_state_ref);
  LIBLOAD(xkb_state_unref);
  LIBLOAD(xkb_state_get_keymap);
  LIBLOAD(xkb_state_update_controls);
  LIBLOAD(xkb_state_update_key);
  LIBLOAD(xkb_state_update_from_event);
  LIBLOAD(xkb_state_update_latched_locked);
  LIBLOAD(xkb_state_update_mask);
  LIBLOAD(xkb_state_key_get_syms);
  LIBLOAD(xkb_state_key_get_utf8);
  LIBLOAD(xkb_state_key_get_utf32);
  LIBLOAD(xkb_state_key_get_one_sym);
  LIBLOAD(xkb_state_key_get_layout);
  LIBLOAD(xkb_state_key_get_level);
  LIBLOAD(xkb_state_serialize_controls);
  LIBLOAD(xkb_state_serialize_mods);
  LIBLOAD(xkb_state_serialize_layout);
  LIBLOAD(xkb_state_mod_name_is_active);
  LIBLOAD(xkb_state_mod_index_is_active);
  LIBLOAD(xkb_state_key_get_consumed_mods2);
  LIBLOAD(xkb_state_key_get_consumed_mods);
  LIBLOAD(xkb_state_mod_index_is_consumed2);
  LIBLOAD(xkb_state_mod_index_is_consumed);
  LIBLOAD(xkb_state_mod_mask_remove_consumed);
  LIBLOAD(xkb_state_layout_name_is_active);
  LIBLOAD(xkb_state_layout_index_is_active);
  LIBLOAD(xkb_state_led_name_is_active);
  LIBLOAD(xkb_state_led_index_is_active);

  _has_xkb = true;
}

bool has_xkb() { return _has_xkb; }

#ifdef __cplusplus
}
#endif
