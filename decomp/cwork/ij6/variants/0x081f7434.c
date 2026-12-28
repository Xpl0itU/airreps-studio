/*
 * app_fn_081F7434 -- S865 stock function at 0x081f7434.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained with its
 * entry stores and the +1000 store, as the render
 * performs them. It looks a1 up through ext_081f7424,
 * logs through ext_08309260, and returns 1 when the
 * entry value is zero, the lookup fails, or the result's
 * +8 word is zero; otherwise it returns the entry value.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f7424(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f7434(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1000) = arg0;
    *(uint32_t *)(_frame + 1004) = arg1;

    uint32_t v = ext_081f7424(arg1, arg1, arg2, arg3);
    *(uint32_t *)(_frame + 1000) = arg1;
    ext_08309260(0x083393DCu, 0x0602577Du, 2, arg0);
    if (arg0 == 0 || v == 0 ||
        *(volatile uint32_t *)(uintptr_t)(v + 8) == 0)
        return 1;
    return arg0;
}
