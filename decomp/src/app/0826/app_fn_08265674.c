/*
 * app_fn_08265674 -- S865 stock function at 0x08265674.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the buffer at
 * frame + 1000 is passed to the first callee as
 * frame + 1015, so the render's zeroing prelude stays.
 * The already-set exit returns the render's r0 at that
 * point, the flag's address 0x142404FC.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f76f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08265674(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    const uint32_t FLAG = 0x142404FCu;
    *(volatile uint8_t *)(_frame + 1015) = 0u;
    uint32_t flag = *(volatile uint8_t *)(uintptr_t)FLAG;
    if (flag != 0)
        return FLAG;
    *(volatile uint8_t *)(uintptr_t)FLAG = 1u;
    *(volatile uint32_t *)(_frame + 1000) = 1u;
    uint32_t t = ext_081f76f4((uint32_t)(uintptr_t)(_frame + 1000) + 0xFu,
                              flag, flag, a0);
    uint32_t back = *(volatile uint8_t *)(_frame + 1015);
    *(volatile uint32_t *)(_frame + 1000) = back;
    return ext_08309260(0x083393F8u, 0x060C15D8u, 2u, t);
}
