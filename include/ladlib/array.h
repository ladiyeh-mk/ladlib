#ifndef LADLIB_ARRAY_H
#define LADLIB_ARRAY_H

// ---------------------------------------------------------------------------------
// Functions returning a pointer give NULL on failure; the old array stays valid.
// Assign to a temporary first, never straight over your array.
// Pointers from array_at go stale after reserve, shrink, grow, insert or append.
// After insert or remove, they may point to a different element.
// In array_pop, out may be NULL, but must not point inside the array.
// ---------------------------------------------------------------------------------

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

void array_set_logging(bool enabled); // false silences array messages

void *array_new(const size_t item_size, const size_t cap); // capacity should be >= 1
void array_destroy(void **parray); // free and set the variable to NULL

size_t array_len(const void *array);
size_t array_cap(const void *array);
void *array_at(void *array, const size_t index); // NULL if out of bounds

void *array_reserve(void **parray, const size_t rcap); //   reserve whatever size you want to but the array have to know the item/type size
void *array_shrinktf(void **parray); // like the name says it, it shrink the array gang
void *array_grow(void **parray); // this one should have been hidden but i guess it's okay to be know and it's a 1.5x growth

void *array_insert(void **parray, const void *item, const size_t index); // insert an item at an index
void *array_append(void **parray, const void *item); // append an item
void *array_remove(void **parray, const size_t index); // removes an item at an index
void *array_pop(void **parray, void *out); // yeah yeahh oh oh
void *array_set(void **parray, const void *item, const size_t index); // set an item and index to 
void *array_clear(void **parray); // do you want me to explain ?

#ifdef __cplusplus
}
#endif

#endif /*   LADLIB_ARRAY_H   */