/*
 * app_fn_0835E26C -- S865 stock function at 0x0835e26c.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the +1008 block is passed to ext_08345bb2 and its +1012
 * slot is reloaded for the closing call. It submits the
 * block through ext_08345bb2, and when the word at
 * 0x0402445C + 28 is zero it runs ext_08365a88 with the
 * word at 0xB000011C; it finishes with the ext_08345bb6
 * tail call on the reloaded slot.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08345bb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08345bb6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08365a88(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0835e26c(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1008) = arg0;
    *(uint32_t *)(_frame + 1012) = arg1;
    *(uint32_t *)(_frame + 1016) = arg2;

    uint32_t v = ext_08345bb2((uint32_t)(uintptr_t)(_frame + 1008) + 4u,
                              arg1, arg2, arg3);
    uint32_t c3 = arg3;
    if (*(volatile uint32_t *)(uintptr_t)(0x0402445Cu + 28) == 0) {
        c3 = *(volatile uint32_t *)(uintptr_t)(0xB0000000u + 284);
        v = ext_08365a88(v, arg1, arg2, c3);
    }
    return ext_08345bb6(*(uint32_t *)(_frame + 1012), arg1, arg2, c3);
}
