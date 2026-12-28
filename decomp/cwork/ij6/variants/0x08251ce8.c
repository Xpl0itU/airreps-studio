/*
 * app_fn_08251CE8 -- S865 stock function at 0x08251ce8.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained with its
 * entry stores and the +1000 store, as the render
 * performs them. It logs through ext_08309260, probes
 * ext_0823c764 with 0 and 5, feeds the results through
 * ext_08251c00 / ext_08251ccc, and when the byte at
 * 0x1423B000 is set it records the second probe in the
 * frame and logs again. Returns the ext_08251ccc result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823c764(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08251c00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08251ccc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08251ce8(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg0; (void)arg1; (void)arg2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1000) = arg0;
    *(uint32_t *)(_frame + 1004) = arg1;
    *(uint32_t *)(_frame + 1008) = arg2;

    ext_08309260(0x08339008u, 0x060AC72Bu, 0, arg3);
    uint32_t a = ext_0823c764(0, 0x060AC72Bu, 0, arg3);
    uint32_t b = ext_0823c764(5, 0x060AC72Bu, 0, arg3);
    ext_08251c00(a, 0x060AC72Bu, 0, arg3);
    uint32_t v = ext_08251ccc(b, 0x060AC72Bu, 0, arg3);
    if (*(volatile uint8_t *)(uintptr_t)0x1423B000u == 0)
        return v;
    *(uint32_t *)(_frame + 1000) = b;
    ext_08309260(0x08339008u, 0x060AC757u, 2, v);
    return v;
}
