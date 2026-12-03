#ifndef STRILS_INTERNAL_H
#define STRILS_INTERNAL_H

#include <stddef.h>
#include <stdint.h>

#define DEFAULT_STRING_CAPACITY 2

typedef struct {

    max_align_t _alignment;
    size_t m_len, m_capacity;

} StringHeader;

#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

#define KiB(n) ((uint64_t) (n) << 10)
#define MiB(n) ((uint64_t) (n) << 20)
#define GiB(n) ((uint64_t) (n) << 30)

// === Helper Utils funcs () ===
static inline StringHeader *string_getheader(char *s) {
    return (StringHeader *) ((uint8_t *) s - sizeof(StringHeader));
}

static inline char *string_getstring(StringHeader *h) {
    return (char *) ((uint8_t *) h + sizeof(StringHeader));
}

char *string_grow(char **string_ptr, const size_t required_cap);
// ===

#endif /* STRILS_INTERNAL_H */