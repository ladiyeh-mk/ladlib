#include <string.h>

#include <stdbool.h>

#include "strils_internal.h"
#include "../../include/ladlib/strils.h"

bool string_equals(const char *s1, const char *s2) {
    if (s1 == s2)   { return true; }
    if (!s1 || !s2) { return false; }

    const size_t len_s1 = string_len(s1);    
    const size_t len_s2 = string_len(s2);
    
    if (len_s1 != len_s2) { return false; }
    return memcmp(s1, s2, len_s1) == 0;
}

int string_compare(const char *s1, const char *s2) {
    if (s1 == s2) { return 0; }

    if (!s1) { return -1; }
    if (!s2) { return  1; }

    const size_t len_s1  = string_len(s1);
    const size_t len_s2  = string_len(s2);

    const size_t min_len = MIN(len_s1, len_s2);
    const int cmp        = memcmp(s1, s2, min_len);

    if (cmp != 0) { return cmp; }

    if (len_s1 < len_s2) { return -1; }
    if (len_s1 > len_s2) { return  1; }

    return 0;
}

size_t string_find_char(const char *string, const char ch) {
    if (!string) { return STRING_NPOS;}

    const size_t len = string_len(string);
    if (len == 0) { return STRING_NPOS; }

    const void *found = memchr(string, (unsigned char) ch, len);
    if (!found) { return STRING_NPOS; }

    return (size_t) ((const char *) found - string);
}

bool string_starts_with(const char *string, const char *prefix) {
    if (!string || !prefix) { return false; }

    const size_t len_s = string_len(string);
    const size_t len_p = strlen(prefix);

    if (len_p > len_s) { return false; }
    if (len_p == 0) { return true; }

    return memcmp(string, prefix, len_p) == 0;
}

bool string_ends_with(const char *string, const char *suffix) {
    if (!string || !suffix) { return false; }

    const size_t len_s = string_len(string);
    const size_t len_x = strlen(suffix);

    if (len_x > len_s) { return false; }

    return memcmp(string + (len_s - len_x), suffix, len_x) == 0;
}

size_t string_find(const char *string, const char *needle) {
    if (!string || !needle) { return STRING_NPOS; }

    const size_t len_s = string_len(string);
    const size_t len_n = strlen(needle);

    if (len_n == 0) { return 0; }
    if (len_n > len_s) { return STRING_NPOS; }

    const size_t last_start = len_s - len_n;
    for (size_t i = 0; i <= last_start; i++) {
        if (memcmp(string + i, needle, len_n) == 0) { return i; }
    }

    return STRING_NPOS;
}