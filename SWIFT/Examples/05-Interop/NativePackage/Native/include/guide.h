//! SWIFT SYSTEMS REFERENCE | STABLE C17 OWNERSHIP CONTRACT
#ifndef SWIFT_REFERENCE_GUIDE_H
#define SWIFT_REFERENCE_GUIDE_H
#include <stddef.h>
#include <stdint.h>
#if defined(_WIN32)
#define GUIDE_EXPORT __declspec(dllexport)
#else
#define GUIDE_EXPORT __attribute__((visibility("default")))
#endif
#ifdef __cplusplus
#define GUIDE_NOEXCEPT noexcept
extern "C" {
#else
#define GUIDE_NOEXCEPT
#endif

typedef struct guide_engine guide_engine;
typedef struct guide_worker guide_worker;
typedef struct guide_error { int32_t code; char message[128]; } guide_error;
typedef struct guide_bytes { uint8_t* data; size_t count; } guide_bytes;
typedef struct guide_api_v1 { uint32_t abi_version; uint32_t struct_size; } guide_api_v1;
// Callback status: 0 = value, 1 = clean end, -1 = cancelled.
// Context is borrowed until destroy returns. Never destroy on the callback thread.
typedef void (*guide_callback)(void* context, uint32_t value, int32_t status);
GUIDE_EXPORT int32_t guide_get_api(uint32_t requested, size_t output_size, guide_api_v1* output) GUIDE_NOEXCEPT;
GUIDE_EXPORT guide_engine* guide_engine_create(guide_error* error) GUIDE_NOEXCEPT;
GUIDE_EXPORT void guide_engine_retain(guide_engine* engine) GUIDE_NOEXCEPT;
GUIDE_EXPORT void guide_engine_release(guide_engine* engine) GUIDE_NOEXCEPT;
GUIDE_EXPORT int32_t guide_engine_sum(guide_engine* engine, const double* values, size_t count, double* output, guide_error* error) GUIDE_NOEXCEPT;
GUIDE_EXPORT int32_t guide_copy_label(guide_engine* engine, guide_bytes* output, guide_error* error) GUIDE_NOEXCEPT;
GUIDE_EXPORT void guide_bytes_release(guide_bytes* bytes) GUIDE_NOEXCEPT;
GUIDE_EXPORT guide_worker* guide_worker_start(uint32_t count, guide_callback callback, void* context, guide_error* error) GUIDE_NOEXCEPT;
GUIDE_EXPORT void guide_worker_cancel(guide_worker* worker) GUIDE_NOEXCEPT;
GUIDE_EXPORT int32_t guide_worker_destroy(guide_worker* worker) GUIDE_NOEXCEPT;
#ifdef __cplusplus
}
#endif
#endif
