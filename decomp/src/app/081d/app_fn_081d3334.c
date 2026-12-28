/*
 * app_fn_081D3334 -- S865 stock function at 0x081d3334.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained with its
 * entry stores and the +1000 stores, as the render
 * performs them. It feeds the field groups of the block
 * at 0x14209F06 (halfword/byte/halfword/byte at +0/+2/+3/
 * +5 and at +6/+8/+9/+11) through ext_081d4c04 twice,
 * then a third time from the block at 0x14209F12 with the
 * first result as the second argument and the second as
 * the fourth, and returns the ext_081d4bb8 result masked
 * to 16 bits.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d4bb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4c04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d3334(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2; (void)arg3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1000) = arg0;
    *(uint32_t *)(_frame + 1004) = arg1;
    *(uint32_t *)(_frame + 1008) = 0;
    *(uint32_t *)(_frame + 1000) = arg0;

    uint32_t b = 0x14209F06u;
    uint32_t v1 = ext_081d4c04(*(volatile uint16_t *)(uintptr_t)b,
                               *(volatile uint8_t *)(uintptr_t)(b + 2),
                               *(volatile uint16_t *)(uintptr_t)(b + 3),
                               *(volatile uint8_t *)(uintptr_t)(b + 5));
    *(uint32_t *)(_frame + 1000) = arg0;
    uint32_t v2 = ext_081d4c04(*(volatile uint16_t *)(uintptr_t)(b + 6),
                               *(volatile uint8_t *)(uintptr_t)(b + 8),
                               *(volatile uint16_t *)(uintptr_t)(b + 9),
                               *(volatile uint8_t *)(uintptr_t)(b + 11));
    *(uint32_t *)(_frame + 1000) = *(volatile uint16_t *)(uintptr_t)0x14206D66u;
    uint32_t v3 = ext_081d4c04(*(volatile uint16_t *)(uintptr_t)0x14209F12u,
                               v1,
                               *(volatile uint16_t *)(uintptr_t)(0x14209F12u + 4),
                               v2);
    uint32_t v4 = ext_081d4bb8(v3, 0, 0x3FFu, v2);
    return v4 & 0xFFFFu;
}
