#pragma once

#include <cstddef>
#include <cstdint>
#ifdef __cplusplus
extern "C" {
#endif

void naga_translate_source(const char *src, uint32_t **out, size_t *out_len);

#ifdef __cplusplus
}
#endif
