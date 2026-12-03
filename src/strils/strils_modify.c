#include <stdio.h>

#include <stdlib.h>
#include <string.h>

#include <stdarg.h>
#include <stdbool.h>

#include "strils_internal.h"
#include "../../include/ladlib/strils.h"

char *string_append_len(char **string_ptr, const char *src, const size_t len) {
    if (!string_ptr || !*string_ptr || !src) { return NULL; }

    char *string         = *string_ptr;
    StringHeader *header = string_getheader(string);
    if (len > SIZE_MAX - sizeof(StringHeader) - 1 - header->m_len) { return NULL; }

    uintptr_t src_addr    = (uintptr_t) src;
    uintptr_t string_addr = (uintptr_t) string;

    bool src_inside_string = src_addr >= string_addr && src_addr <=  string_addr + header->m_len;
    size_t src_offset      = src_inside_string ? (size_t) (src_addr - string_addr) : 0;

    if (header->m_len + len >= header->m_capacity) {
        if (!string_grow(string_ptr, header->m_len + len + 1)) { return NULL; }

        string = *string_ptr;
        header = string_getheader(string);
    }

    if (src_inside_string) { src = (const char *) string + src_offset; }
    memmove(string + header->m_len, src, len);

    header->m_len += len;
    string[header->m_len] = '\0';

    return *string_ptr;
}

char *string_append(char **string_ptr, const char *src) {
    if (!string_ptr || !*string_ptr || !src) { return NULL; }

    const size_t len = strlen(src);
    return string_append_len(string_ptr, src, len);
}

char *string_append_fmt(char **string_ptr, const char *format, ...) {
    if (!string_ptr || !*string_ptr || !format) { return NULL; }

    char *string         = *string_ptr;
    StringHeader *header = string_getheader(string);

    va_list args, args_dup;
    va_start(args, format);
    va_copy(args_dup, args);

    int needed = vsnprintf(NULL, 0, format, args);
    if (needed < 0 || (size_t) needed > SIZE_MAX - sizeof(StringHeader) - 1 - header->m_len) { va_end(args_dup); va_end(args); return NULL; }

    const size_t cap = (size_t) needed + 1;
    char *buffer     = string_with_capacity(cap);

    if (!buffer) { va_end(args_dup); va_end(args); return NULL; }
    vsnprintf(buffer, cap, format, args_dup);

    va_end(args_dup);
    va_end(args);

    if (!string_append_len(string_ptr, buffer, (size_t) needed)) { string_destroy(&buffer); return NULL; }
    string_destroy(&buffer);

    return *string_ptr;
}

char *string_insert(char **string_ptr, const char *src, const size_t index) {
    if (!string_ptr || !*string_ptr || !src) { return NULL; }

    char *string         = *string_ptr;
    StringHeader *header = string_getheader(string);
    if (index > header->m_len) { return NULL; }

    const size_t len = strlen(src);
    if (len > SIZE_MAX - sizeof(StringHeader) - 1 - header->m_len) { return NULL; }

    char *src_copy = string_new_len(src, len);
    if(!src_copy) { return NULL; }

    if (header->m_len + len >= header->m_capacity) {
        if (!string_grow(string_ptr, header->m_len + len + 1)) { string_destroy(&src_copy); return NULL; }

        string = *string_ptr;
        header = string_getheader(string);
    }

    memmove(string + index + len, string + index, header->m_len - index + 1);
    memcpy(string + index, src_copy, len);
    header->m_len += len;

    string_destroy(&src_copy);
    return *string_ptr;
}

char *string_set(char **string_ptr, const char *src) {
    if (!string_ptr || !*string_ptr || !src) { return NULL; }

    char *string         = *string_ptr;
    StringHeader *header = string_getheader(string);

    const size_t len     = strlen(src);
    if (len > SIZE_MAX - sizeof(StringHeader) - 1) { return NULL; }

    uintptr_t src_addr    = (uintptr_t) src;
    uintptr_t string_addr = (uintptr_t) string;

    bool src_inside_string = src_addr >= string_addr && src_addr <=  string_addr + header->m_len;
    size_t src_offset      = src_inside_string ? (size_t) (src_addr - string_addr) : 0;

    if (len >= header->m_capacity) {
        if (!string_grow(string_ptr, len + 1)) { return NULL; }

        string = *string_ptr;
        header = string_getheader(string);
    }

    if (src_inside_string) { src = (const char *) string + src_offset; }
    memmove(string, src, len);

    header->m_len         = len;
    string[header->m_len] = '\0';

    return *string_ptr;
}

char *string_push(char **string_ptr, const char ch) {
    if (!string_ptr || !*string_ptr) { return NULL; }

    return string_append_len(string_ptr, &ch, 1);
}

char *string_shrink_to_fit(char **string_ptr) {
    if (!string_ptr || !*string_ptr) { return NULL; }

    char *string         = *string_ptr;
    StringHeader *header = string_getheader(string);

    const size_t new_cap = header->m_len + 1;
    if (new_cap == header->m_capacity) { return *string_ptr; }

    char *raw = realloc(header, sizeof(StringHeader) + new_cap);
    if (!raw) { return NULL; }

    header             = (StringHeader *) raw;
    header->m_capacity = new_cap;

    *string_ptr = string_getstring(header);
    return *string_ptr;
}

int string_pop(char *string) {
    if (!string) { return -1; }

    StringHeader *header = string_getheader(string);
    if (header->m_len == 0) { return -1; }

    header->m_len--;
    unsigned char popped = (unsigned char) string[header->m_len];
    string[header->m_len] = '\0';

    return popped;
}

bool string_erase(char *string, const size_t pos, size_t count) {
    if (!string) { return false; }

    StringHeader *header = string_getheader(string);
    if (pos >= header->m_len) { return false; }
    if (count >= header->m_len - pos) { count = header->m_len - pos; }

    memmove(string + pos, string + pos + count, header->m_len - pos - count + 1); // this shi is some kind of dark magic gang
    header->m_len -= count;

    return true;
}