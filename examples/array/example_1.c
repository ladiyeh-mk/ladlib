#include <ladlib/array.h>
#include <stdio.h>

int main(void)
{
    const size_t cap = 10;
    int *nums = array_new(sizeof(int), cap);
    if (!nums) { printf("Failed to allocate.\n"); return 1; }

    for (size_t i = 0; i < cap; i++) {
        if (!array_append((void **) &nums, &i)) {
            
            array_destroy((void **) &nums);
            return 1;
        }
    }

    for (size_t i = 0; i < cap; i++) { printf("nums[%zu]: %d\n", i, nums[i]); }
    array_destroy((void **) &nums);
    return 0;
} // -fsanitize=address,undefined -g