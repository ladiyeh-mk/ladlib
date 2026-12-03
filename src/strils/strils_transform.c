#include <ctype.h>

#include <string.h>
#include <stdbool.h>

#include "strils_internal.h"
#include "../../include/ladlib/strils.h"

// 
#include "../../include/ladlib/array.h"


char *string_to_upper(char *string) {
    if (!string) { return NULL; }

    const size_t len = string_len(string);
    for (size_t i = 0; i < len; i++) {
        string[i] = (char) toupper((unsigned char) string[i]);
    }

    return string;
}

char *string_to_lower(char *string) {
    if (!string) { return NULL; }

    const size_t len = string_len(string);
    for (size_t i = 0; i < len; i++) {
        string[i] = (char) tolower((unsigned char) string[i]);
    }

    return string;
}

char *string_trim(char *string) {
    if (!string) { return NULL; }

    StringHeader *header  = string_getheader(string);
    const size_t len_s = string_len(string);

    size_t start_cursor = 0;
    while (start_cursor < len_s && isspace((unsigned char) string[start_cursor])) { start_cursor++; }

    if (start_cursor == len_s) {

        header->m_len         = 0;
        string[header->m_len] = '\0';

        return string;
    }

    size_t end_cursor = len_s - 1;
    while (end_cursor > start_cursor && isspace((unsigned char) string[end_cursor])) { end_cursor--; }

    size_t new_length = (end_cursor - start_cursor) + 1;
    memmove(string, string + start_cursor, new_length);

    header->m_len         = new_length;
    string[header->m_len] = '\0';

    return string;
}

char *string_substring(const char *string, const size_t start, size_t count) {
    if (!string) { return NULL; }

    const size_t len_s = string_len(string);
    if (start >= len_s) { return NULL; }
    if (count > len_s - start) { count = len_s - start; }

    return string_new_len(string + start, count);
}

char *string_replace(char **string_ptr, const char *from, const char *to) {
    if (!string_ptr || !*string_ptr || !from || !to) { return NULL; }

    char *string = *string_ptr;
    const size_t len_s = string_len(string);

    const size_t len_f = strlen(from);
    if (!len_f) { return *string_ptr; }

    if (string_find(string, from) == STRING_NPOS) { return *string_ptr; }
    const size_t len_t = strlen(to);

    char *temp = string_with_capacity(len_s + 1);
    if (!temp) { return NULL; }

    size_t cursor = 0;
    size_t last   = 0;

    while (cursor + len_f <= len_s) {

        if (memcmp(string + cursor, from, len_f) == 0) {

            if (cursor > last) {
                if (!string_append_len(&temp, string + last, cursor - last)) { string_destroy(&temp); return NULL; }
            }

            if (!string_append_len(&temp, to, len_t)) { string_destroy(&temp); return NULL; }

            cursor += len_f;
            last    = cursor;

        } else { cursor++; }

    }

    if (len_s > last) {
        if (!string_append_len(&temp, string + last, len_s - last)) { string_destroy(&temp); return NULL; }
    }

    string_destroy(string_ptr);
    *string_ptr = temp;

    return *string_ptr;
}

char *string_join(char **parts, const char *sep) {
    if (!parts || !sep) { return NULL; }

    const size_t len = array_len((const void *) parts);
    if (!len) { return string_new(""); }

    for (size_t i = 0; i < len; i++) { if (!parts[i]) { return NULL; } }

    size_t total = 0;
    for (size_t i = 0; i < len; i++) {

        const size_t piece_len = string_len(parts[i]);
        if (piece_len > SIZE_MAX - total) { return NULL; }

        total += piece_len;
    }

    const size_t sep_len = strlen(sep);
    if (len > 1 && sep_len > 0) {

        const size_t sep_slots = len - 1;
        if (sep_len > SIZE_MAX / sep_slots) { return NULL; }

        const size_t sep_total = sep_len * sep_slots;
        if (sep_total > SIZE_MAX - total) { return NULL; }

        total += sep_total;
    }

    char *result = string_with_capacity(total + 1);
    if (!result) { return NULL; }

    for (size_t i = 0; i < len; i++) {

        if (!string_append_len(&result, parts[i], string_len(parts[i]))) {
            string_destroy(&result);
            return NULL;
        }

        if (i + 1 < len && sep_len > 0) {
            if (!string_append_len(&result, sep, sep_len)) {
                string_destroy(&result);
                return NULL;
            }
        }

    }

    return result;
}

void string_split_destroy(char ***parts_ptr) {
    if (!parts_ptr || !*parts_ptr) { return; }

    char **parts     = *parts_ptr;
    const size_t len = array_len((const void *) parts);

    for (size_t i = 0; i < len; i++) { string_destroy(&parts[i]); }
    array_destroy((void **) parts_ptr);
}

char **string_split(const char *string, const char *sep) {
    if (!string || !sep) { return NULL; }

    const size_t len_s   = string_len(string);
    const size_t len_sep = strlen(sep);

    if (!len_sep) { return NULL; }

    char **parts = array_new(sizeof(char *), 0);
    if (!parts) { return NULL; }

    size_t cursor = 0;
    size_t last   = 0;

    while (len_sep <= len_s - cursor) {
        if (memcmp(string + cursor, sep, len_sep) == 0) {

            char *piece = string_new_len(string + last, cursor - last);
            if (!piece) { string_split_destroy(&parts); return NULL; }

            if (!array_append((void **) &parts, &piece)) {

                string_destroy(&piece);
                string_split_destroy(&parts);
                return NULL;

            }

            cursor += len_sep;
            last    = cursor;

        } else { cursor++; }
    }

    char *tail = string_new_len(string + last, len_s - last);
    if (!tail) { string_split_destroy(&parts); return NULL; }

    if (!array_append((void **) &parts, &tail)) {

        string_destroy(&tail);
        string_split_destroy(&parts);
        return NULL;

    }

    return parts;
}

