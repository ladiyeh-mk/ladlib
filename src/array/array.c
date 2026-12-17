#include "array_internals.h"

#include <stdlib.h>
#include <stdint.h>

bool g_array_logging = true;
void array_set_logging(bool enabled) { g_array_logging = enabled; }

void *array_new(const size_t item_size, const size_t cap)
{
    if (!item_size) { array_error_msg("No item size has been given"); return NULL; }
    if (!cap) { array_error_msg("No capacity has been given"); return NULL; }

    if (item_size > (SIZE_MAX - ARRAYHEADER_SIZE) / cap) { array_error_msg("The given item size is bigger than your mom"); return NULL; }

    ArrayHeader *header = malloc(ARRAYHEADER_SIZE + item_size * cap);
    if (!header) { array_error_msg("Could not allocate the array, no memory!"); return NULL; }

    header->m_len       = 0;
    header->m_capacity  = cap;
    header->m_item_size = item_size;

    return get_data(header);
}

void array_destroy(void **parray) // parray for pointer array
{
    if (!parray || !*parray) { array_error_msg("No parray has been given"); return; }

    void *array         = *parray;
    ArrayHeader *header = get_header(array);

    free(header);
    (*parray) = NULL;
}