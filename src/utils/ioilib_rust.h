#pragma once

#ifdef __cplusplus
extern "C" {
#endif

// Generic function for calling Box::from_raw on any leaked Rust types.
void ioilib_rust_type_free(void *ptr);

#ifdef __cplusplus
}
#endif
