#pragma once

#ifdef __cplusplus
extern "C" {
#endif

/* fitix - General Utilities Library
 * This header provides a C-compatible interface for select fitix features.
 * For full C++ API, include individual headers from inc/fitix/.
 */

#include <stdint.h>
#include <stddef.h>

/* Math */
float fitix_clamp(float value, float lo, float hi);
float fitix_lerp(float a, float b, float t);

/* String (C-compatible) */
int fitix_str_starts_with(const char* str, const char* prefix);
int fitix_str_ends_with(const char* str, const char* suffix);
size_t fitix_str_length(const char* str);

#ifdef __cplusplus
}
#endif
