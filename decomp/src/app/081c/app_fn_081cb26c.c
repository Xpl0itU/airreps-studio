/*
 * app_fn_081CB26C -- S865 stock function at 0x081cb26c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the two-word record at
 * frame + 992 is rebuilt per entry and passed to the
 * first per-entry callee. The return value is the last
 * per-entry callee's result, or the entry argument when
 * no entry fires.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cc530(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cc65c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ccc78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309030(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081cb26c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t ret = a0;
    for (uint32_t i = 0; i != 3; i++) {
        uint32_t c = *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x14209056u
                                           + i);
        if (c == 0)
            continue;
        uint32_t v = *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x0830C21Cu
                                           + i);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x1420904Cu + i) =
            (uint8_t)i;
        *(volatile uint8_t *)(_frame + 992) = (uint8_t)0x00000002u;
        *(volatile uint32_t *)(_frame + 996) = 0u;
        ext_081cc65c(v, (uint32_t)(uintptr_t)(_frame + 992), c, 0u);
        ext_081cc530(v, 0x081CB2D5u, 0x1420904Cu + i, 0u);
        ext_08309030(v, 0x081CB2D5u, 0x1420904Cu + i, 0u);
        ret = ext_081ccc78(
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x0830C23Bu + i),
            0x081CB2D5u, 0x1420904Cu + i, 0x0830C23Bu);
    }
    return ret;
}
