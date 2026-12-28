/*
 * app_fn_081E5C48 -- S865 stock function at 0x081e5c48.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the record at _frame + 1000 is a real call buffer for
 * ext_081e5a68 and its first word is dereferenced after
 * the call. A null out-pointer returns ~5; a non-zero
 * ext_081e5a68 result is returned; otherwise the words at
 * node + 12 and node + 20 land in the two out-pointers
 * and 0 is returned. a0/a3 roles are not establishable
 * and stay neutral (2 neutral parameters).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e5a68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e5c48(uint32_t a0, uint32_t dst1, uint32_t dst2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame;
    *(uint32_t *)(_frame + 1000) = a0;
    *(uint32_t *)(_frame + 1004) = dst1;
    *(uint32_t *)(_frame + 1008) = dst2;
    if (dst1 == 0 || dst2 == 0)
        return ~5u;
    uint32_t r = ext_081e5a68(a0, (uint32_t)(uintptr_t)(_frame + 1000),
                              (uint32_t)(uintptr_t)(_frame + 1004), a3);
    if (r != 0)
        return r;
    uint32_t node = *(volatile uint32_t *)(_frame + 1000);
    *(volatile uint32_t *)(uintptr_t)dst1 =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)node + 12);
    *(volatile uint32_t *)(uintptr_t)dst2 =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)node + 20);
    return 0;
}
