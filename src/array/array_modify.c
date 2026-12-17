#include "array_internals.h"

#include <stdint.h>
#include <string.h>

void *array_insert(void **parray, const void *item, const size_t index)
{
    if (!parray || !*parray) { array_error_msg("No valid parray has been given"); return NULL; }
    if (!item) { array_error_msg("No valid item has been given"); return NULL; }

    ArrayHeader *header = get_header(*parray);
    if (index > header->m_len) { array_error_msg("Out of bound, trying to access restricted mem."); return NULL; }

    const uintptr_t item_addr  = (uintptr_t) item;
    const uintptr_t array_addr = (uintptr_t) (*parray);

    const int inside = (item_addr >= array_addr) && (item_addr < array_addr + header->m_len * header->m_item_size);
    size_t offset = (inside) ? (size_t) (item_addr - array_addr) : 0;

    if (header->m_len >= header->m_capacity) {
        if (!array_grow(parray)) { return NULL; }
        header = get_header(*parray);
    }

    unsigned char *slot = (unsigned char *) (*parray) + header->m_item_size * index;
    memmove(slot + header->m_item_size, slot, (header->m_len - index) * header->m_item_size);

    if (inside) {
        if (offset >= index * header->m_item_size) { offset += header->m_item_size; }
        item = (const void *) ((unsigned char *) (*parray) + offset);
    }
    memmove(slot, item, header->m_item_size);

    header->m_len++;
    return *parray;
}

void *array_append(void **parray, const void *item)
{
    if (!parray || !*parray) { array_error_msg("No valid parray has been given"); return NULL; }

    ArrayHeader *header = get_header(*parray);
    return array_insert(parray, item, header->m_len);
}

void *array_remove(void **parray, const size_t index)
{
    if (!parray || !*parray) { array_error_msg("No valid parray has been given"); return NULL; }
    ArrayHeader *header = get_header(*parray);

    if (index >= header->m_len) { array_error_msg("In remove, index should be < to array len"); return NULL;}
    memmove(
        (unsigned char *) (*parray) + header->m_item_size * index,
        (unsigned char *) (*parray) + header->m_item_size * (index + 1),
        (size_t) (header->m_len - index - 1) * header->m_item_size
    );

    header->m_len--;
    return *parray;
}

void *array_pop(void **parray, void *out)
{
    if (!parray || !*parray) { array_error_msg("No valid parray has been given"); return NULL; }

    ArrayHeader *header = get_header(*parray);
    if (!header->m_len) { array_error_msg("Nothing to pop"); return NULL; }

    const uintptr_t out_addr   = (uintptr_t) out;
    const uintptr_t array_addr = (uintptr_t) *parray;

    const int inside = (out_addr >= array_addr) && (out_addr < array_addr + header->m_item_size * header->m_len);
    if (inside) {
        array_warning_msg("In pop, out is in the array"); return NULL;
    }

    header->m_len--;
    if (out) {
        memmove(out, (unsigned char *) (*parray) + header->m_item_size * (header->m_len), header->m_item_size);
    }

    return *parray;
}

void *array_set(void **parray, const void *item, const size_t index)
{
    if (!parray || !*parray) { array_error_msg("No valid parray has been given"); return NULL; }
    if (!item) { array_error_msg("No valid item has been given"); return NULL; }

    ArrayHeader *header = get_header(*parray);
    if (index >= header->m_len) { array_error_msg("In set, index should be < to array len"); return NULL; }

    memmove((unsigned char *) *parray + header->m_item_size * index, item, header->m_item_size);
    return *parray;
}

void *array_clear(void **parray)
{
    if (!parray || !*parray) { array_error_msg("No valid parray has been given"); return NULL; }

    get_header(*parray)->m_len = 0;
    return *parray;
}