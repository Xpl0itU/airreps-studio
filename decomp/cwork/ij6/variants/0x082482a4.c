/*
 * app_fn_082482A4 -- S865 stock function at 0x082482a4.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained with its
 * entry stores, as the render performs them. It logs the
 * byte at 0x1420782C + 5 through ext_08309260, then
 * stores the entry byte at that address, clearing the
 * byte at 0x1423ADB8 first whenever the entry value is
 * nonzero, and returns the log result -- except for a
 * zero entry with a nonzero byte, which stores and
 * returns the entry value (0).
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082482a4(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2; (void)arg3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1000) = arg0;
    *(uint32_t *)(_frame + 1004) = arg1;
    *(uint32_t *)(_frame + 1008) = arg2;
    *(uint32_t *)(_frame + 1000) = arg0;

    uint32_t b = *(volatile uint8_t *)(uintptr_t)(0x1420782Cu + 5);
    uint32_t v = ext_08309260(0x08339008u, 0x060A2BC7u, 2, b);
    uint32_t b2 = *(volatile uint8_t *)(uintptr_t)(0x1420782Cu + 5);
    if (b2 != 0 && arg0 == 0) {
        *(volatile uint8_t *)(uintptr_t)(0x1420782Cu + 5) = (uint8_t)arg0;
        return arg0;
    }
    if (arg0 != 0)
        *(volatile uint8_t *)(uintptr_t)0x1423ADB8u = 0;
    *(volatile uint8_t *)(uintptr_t)(0x1420782Cu + 5) = (uint8_t)arg0;
    return v;
}
