#include "array_internals.h"

#include <ladlib/array.h>
#include <stdlib.h>
#include <stdint.h>

// #include <string.h>

void *array_reserve(void **parray, const size_t rcap) // rcap for required cap, i expect you to  be thanksful for my brief explanation.
{
    if (!parray || !*parray) { array_error_msg("No parray has been given"); return NULL; }

    void *array         = *parray;
    ArrayHeader *header = get_header(array);

    if (rcap <= header->m_capacity) {
        array_error_msg("What an interresting fellas are ya ? requesting a rcap < to the current cap ? may god bless ya!");
        return *parray;
    }

    if (rcap > (SIZE_MAX - ARRAYHEADER_SIZE) / header->m_item_size) {
        array_error_msg("What a greedy fellas are ya ? go to the corner and think about what you did");
        return NULL;
    }

    void *raw = realloc(header, ARRAYHEADER_SIZE + header->m_item_size * rcap);
    if (!raw) { array_error_msg("Could not reallocate!"); return NULL; }

    header = (ArrayHeader *) raw;
    header->m_capacity = rcap;

    *parray = get_data(header);
    return *parray;
}

void *array_shrinktf(void **parray) // shrinktf for shrink to fit
{
    if (!parray || !*parray) { array_error_msg("No parray has been given"); return NULL; }

    ArrayHeader *header = get_header(*parray);
    const size_t len    = header->m_len;

    if (header->m_len == header->m_capacity) {
        array_warning_msg("What an interresting fellas are ya ? requesting a length == to the current cap ? may god bless ya!");
        return *parray;
    }

    void *raw = realloc(header, ARRAYHEADER_SIZE + header->m_len * header->m_item_size);
    if (!raw) { array_error_msg("Could not reallocate!"); return NULL; }

    header = (ArrayHeader *) raw;
    header->m_capacity = len;

    *parray = get_data(header);
    return *parray;
}

void *array_grow(void **parray)
{
    if (!parray || !*parray) { array_error_msg("No parray has been given"); return NULL; }

    void *array         = *parray;
    ArrayHeader *header = get_header(array);

    const size_t growth = ARRAY_MAX(header->m_capacity >> 1, ARRAY_DEFAULT_CAP);

    if (header->m_capacity > SIZE_MAX - growth) { array_error_msg("Growth overflow!"); return NULL; }
    return array_reserve(parray, header->m_capacity + growth);
}

