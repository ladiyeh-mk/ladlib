#ifndef ARRAY_INTERNALS_H
#define ARRAY_INTERNALS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

typedef struct ArrayHeader
{
    _Alignas(max_align_t) size_t m_len;
    size_t m_capacity;
    size_t m_item_size;
} ArrayHeader;

#define ARRAYHEADER_SIZE \
    ((sizeof(ArrayHeader) + _Alignof(max_align_t) - 1) \
    & ~((size_t)_Alignof(max_align_t) - 1))

// #define ARRAYHEADER_SIZE (sizeof(ArrayHeader))
#define ARRAY_DEFAULT_CAP 4
#define ARRAY_MAX(a, b) (((a) > (b)) ? (a) : (b))
#define ARRAY_MIN(a, b) (((a) < (b)) ? (a) : (b))

extern bool g_array_logging;
static inline void array_log(const char *level, const char *msg)
{
    if (!g_array_logging) { return; }
    fprintf(stderr, "[ARRAY %s] %s\n", level, msg ? msg : "(no message)");
}

static inline void array_error_msg(const char *msg)   { array_log("ERROR", msg); }
static inline void array_warning_msg(const char *msg) { array_log("WARNING", msg); }

static inline ArrayHeader *get_header(const void *data)
{
    return (ArrayHeader *) ((unsigned char *) data - ARRAYHEADER_SIZE);
}

static inline void *get_data(ArrayHeader *header)
{
    return (unsigned char *) header + ARRAYHEADER_SIZE;
}

void *array_grow(void **parray); // too lazy to include array.h because i need a single functions.

#endif /* ARRAY_INTERNALS_H */