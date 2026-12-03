#include <string.h>
#include <stdlib.h>

#include "strils_internal.h"

// === Accessors funcs () ===
void string_clear(char *string) {
    if (!string) { return; }
    StringHeader *header  = string_getheader(string);

    header->m_len         = 0;
    string[header->m_len] = '\0';
}

size_t string_len(const char *string) {
    if (!string) { return 0; }

    StringHeader *header = string_getheader((char *) string);
    return header->m_len;
}

size_t string_capacity(const char *string) {
    if (!string) { return 0; }

    StringHeader *header = string_getheader((char *) string);
    return header->m_capacity;
}
// ===

char *string_new_len(const char *src, const size_t len) {
    if (!src) { return NULL; }
    if (len > (SIZE_MAX - sizeof(StringHeader) - 1)) { return NULL; }

    char *raw = (char *) malloc(
        sizeof(StringHeader) + len + 1
    );
    if (!raw) { return NULL; }

    StringHeader *header = (StringHeader *) raw;
    header->m_len        = len;
    header->m_capacity   = len + 1;

    char *string = string_getstring(header);
    memcpy(string, src, len);
    string[len]  = '\0';

    return string;
}

char *string_new(const char *src) {
    if (!src) { return NULL; }

    const size_t len = strlen(src);
    return string_new_len(src, len);
}

char *string_dup(const char *src) {
    if (!src) { return NULL; }

    const size_t len = string_len(src);
    return string_new_len(src, len);
}

char *string_reserve(char **string_ptr, const size_t capacity) {
    if (!string_ptr || !*string_ptr) { return NULL; }

    char *string         = *string_ptr;
    StringHeader *header = string_getheader(string);

    if (capacity <= header->m_capacity) { return *string_ptr; }
    if (capacity > (SIZE_MAX - sizeof(StringHeader))) { return NULL; }

    char *raw = realloc(header, sizeof(StringHeader) + capacity);
    if (!raw) { return NULL; }

    header             = (StringHeader *) raw;
    header->m_capacity = capacity;

    *string_ptr = string_getstring(header);
    return *string_ptr;
}

char *string_with_capacity(size_t capacity) {
    if (!capacity) { capacity = DEFAULT_STRING_CAPACITY; }
    if (capacity > SIZE_MAX - sizeof(StringHeader)) { return NULL; }

    char *raw = (char *) malloc(sizeof(StringHeader) + capacity);
    if (!raw) { return NULL; }

    StringHeader *header = (StringHeader *) raw;
    header->m_len        = 0;
    header->m_capacity   = capacity;

    char *string          = string_getstring(header);
    string[header->m_len] = '\0';

    return string;
}


void string_destroy(char **string_ptr) {
    if (!string_ptr || !*string_ptr) { return; }

    char *string         = *string_ptr;
    StringHeader *header = string_getheader(string);

    free(header);
    *string_ptr = 0;
}

char *string_grow(char **string_ptr, const size_t required_cap) {
    char *string         = *string_ptr;
    StringHeader *header = string_getheader(string);

    size_t new_cap = required_cap;
    if (header->m_capacity >= required_cap) { return *string_ptr; }

    const size_t growth = header->m_capacity >> 1;
    if (!growth) { return NULL; }

    if (header->m_capacity <= SIZE_MAX - sizeof(StringHeader) - growth
        && header->m_capacity + growth > new_cap) {
        new_cap = header->m_capacity + growth;
    }
    
    return string_reserve(string_ptr, new_cap);
}