#ifndef LADLIB_STRILS_H
#define LADLIB_STRILS_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef STRING_NPOS
#  define STRING_NPOS SIZE_MAX
#endif

#if defined(__GNUC__) || defined(__clang__)
#  define LADLIB_PRINTF_FORMAT(fmt, args) __attribute__((format(printf, fmt, args)))
#else
#  define LADLIB_PRINTF_FORMAT(fmt, args)
#endif

/* Constructors & Destructor */
char    *string_new(const char *src);
char    *string_new_len(const char *src, size_t len);
char    *string_dup(const char *src);
void     string_destroy(char **string_ptr);

/* Capacity & Mutators */
char    *string_reserve(char **string_ptr, size_t capacity);
char    *string_with_capacity(size_t capacity);
void     string_clear(char *string);
char    *string_shrink_to_fit(char **string_ptr);

/* Accessors */
size_t   string_len(const char *string);
size_t   string_capacity(const char *string);

/* Modification (return the string, or NULL on failure; on failure the
 * original string is left unchanged) */
char    *string_append_len(char **string_ptr, const char *src, size_t len);
char    *string_append(char **string_ptr, const char *src);
char    *string_append_fmt(char **string_ptr, const char *format, ...)
            LADLIB_PRINTF_FORMAT(2, 3);
char    *string_push(char **string_ptr, char ch);
char    *string_set(char **string_ptr, const char *src);
char    *string_insert(char **string_ptr, const char *src, size_t index);

/* In-place removal (never reallocate) */
int      string_pop(char *string);                          /* byte 0-255, or -1 if empty/NULL */
bool     string_erase(char *string, size_t pos, size_t count);

/* Comparison & Search */
/* Both arguments are library strings (they use the stored length).
 * Two NULLs are equal; a NULL is smaller than any non-NULL string. */
bool     string_equals(const char *s1, const char *s2);
int      string_compare(const char *s1, const char *s2);   /* <0, 0 or >0: test the sign only */

/* The second argument is a plain NUL-terminated C string (literals are fine). */
bool     string_starts_with(const char *string, const char *prefix);
bool     string_ends_with(const char *string, const char *suffix);

/* Return the index of the first match, or STRING_NPOS if none.
 * string_find returns 0 for an empty needle. string_find_char can find an embedded '\0'. */
size_t   string_find(const char *string, const char *needle);
size_t   string_find_char(const char *string, char ch);

/* Transform */
char    *string_to_upper(char *string);                     /* in place, returns string */
char    *string_to_lower(char *string);                     /* in place, returns string */
char    *string_trim(char *string);                         /* in place, strips whitespace both ends */
char    *string_substring(const char *string, size_t start, size_t count);  /* new string, count clamped, NULL if start > len */
char    *string_replace(char **string_ptr, const char *from, const char *to); /* all matches, may move the string */

/* Split / Join
 * string_split returns an array (see array.h) of new strings: use array_len()
 * for the count and string_split_destroy() to free it. */
char   **string_split(const char *string, const char *sep); /* NULL on failure or empty sep */
void     string_split_destroy(char ***parts_ptr);           /* frees strings + array, sets handle to NULL */
char    *string_join(char **parts, const char *sep);        /* new string, NULL on failure */

#ifdef __cplusplus
}
#endif

#endif /* LADLIB_STRILS_H */