#include "array_internals.h"

size_t array_len(const void **parray)
{
    if (!parray || !*parray) { array_error_msg("No parray has been given"); return 0; }

    const ArrayHeader *header = (const ArrayHeader *) ((const unsigned char *) (*parray) - (const size_t) ARRAYHEADER_SIZE); // why write it like that ? cuz to lazy to write a function for it.
    return header->m_len;
}

size_t array_cap(const void **parray)
{
    if (!parray || !*parray) { array_error_msg("No parray has been given"); return 0; }

    const ArrayHeader *header = (const ArrayHeader *) ((const unsigned char *) (*parray) - (const size_t) ARRAYHEADER_SIZE); // why write it like that ? cuz to lazy to write a function for it.
    return header->m_capacity; // yeah i basically copied the len function, you shameless for expecting some genius code.
}

void *array_at(void **parray, const size_t index)
{
    if (!parray || !*parray) { array_error_msg("No parray has been given"); return NULL; }

    const ArrayHeader *header = get_header(*parray);
    if (index >= header->m_len) { array_error_msg("In at, index should be < to array len"); return NULL; }

    return (unsigned char *) (*parray) + header->m_item_size * index;
}
