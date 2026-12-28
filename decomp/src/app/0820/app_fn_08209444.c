/*
 * app_fn_08209444 -- S865 stock function at 0x08209444.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained with its
 * entry stores and the +992/+996 stores, as the render
 * performs them. It logs the byte at 0x14232998 through
 * ext_08309260, dispatches through the function pointer
 * in the table at 0x083101BC indexed by that byte
 * (called with the byte block address, the entry values
 * and the pointer itself), records the entry value and
 * the result at _frame + 992/+996, logs again and
 * returns the result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08209444(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg2; (void)arg3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 992) = arg0;
    *(uint32_t *)(_frame + 996) = arg1;

    uint32_t b = *(volatile uint8_t *)(uintptr_t)0x14232998u;
    *(uint32_t *)(_frame + 992) = arg0;
    ext_08309260(0x08338CA4u, 0x0606B56Fu + 0x74u, 2, b);
    uint32_t b2 = *(volatile uint8_t *)(uintptr_t)0x14232998u;
    uint32_t fn = *(volatile uint32_t *)(uintptr_t)(0x083101BCu + (b2 << 2));
    uint32_t v = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(
        uintptr_t)fn)(0x14232998u, arg0, arg1, fn);
    uint32_t b3 = *(volatile uint8_t *)(uintptr_t)0x14232998u;
    *(uint32_t *)(_frame + 992) = arg0;
    *(uint32_t *)(_frame + 996) = v;
    ext_08309260(0x08338CA4u, 0x0606B56Fu + 0xDDu, 3, b3);
    return v;
}
