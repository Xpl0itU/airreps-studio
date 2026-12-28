/*
 * app_fn_081CE5F4 -- S865 stock function at 0x081ce5f4.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the two-word record at
 * frame + 1000 (0, 4) is passed to two callees, and the
 * second call's second argument is the record's second
 * word reloaded from frame + 1004 (the value 4 the record
 * store wrote there, not the entry argument).
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e63e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e640c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081ce5f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t rec = (uint32_t)(uintptr_t)(_frame + 1000);
    *(volatile uint32_t *)(_frame + 1000) = 0u;
    *(volatile uint32_t *)(_frame + 1004) = 4u;
    uint32_t t = ext_081e63e0(0x2045u, rec, rec + 4u, 4u);
    if (t != 0) {
        ext_08309260(0x08339318u, 0x06002837u, 0u, 4u);
        return 0;
    }
    *(volatile uint16_t *)(_frame + 1001) = (uint16_t)(a0 & 0x1FFu);
    uint32_t w = *(volatile uint32_t *)(_frame + 1004);
    return ext_081e640c(0x2045u, rec, w, 4u);
}
