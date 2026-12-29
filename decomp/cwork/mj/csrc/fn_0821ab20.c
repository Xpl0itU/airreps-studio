/*
 * app_fn_0821AB20 -- S865 stock function at 0x0821ab20.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame cell at _frame + 1014 is the result
 * halfword: it is zeroed at entry, passed to the
 * calls by pointer and read back as the return
 * value, so the frame and its stores stay.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e86c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08219ee4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821a27a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0821ab20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    *(volatile uint16_t *)(_frame + 1014) = 0u;
    uint32_t cell = (uint32_t)(uintptr_t)(_frame + 1014);
    uint32_t t = ext_0821a27a(a0, a1, a2, 0u);
    uint32_t code = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 8);
    if (code == 1u) {
        if (t != 0) ext_0820e86c(4u, t + 1u, cell, code);
        return *(volatile uint16_t *)(_frame + 1014);
    }
    if (code == 3u || code == 0u) {
        if (t == 0) {
            uint32_t u = ext_082186b8(0x0Eu, a1, a2, code);
            if (u != 0) ext_08219ee4(4u, u + 4u, cell, code);
        } else {
            ext_08219ee4(4u, t + 1u, cell, code);
        }
    }
    return *(volatile uint16_t *)(_frame + 1014);
}
