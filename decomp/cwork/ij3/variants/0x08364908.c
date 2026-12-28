/*
 * app_fn_08364908 -- S865 stock function at 0x08364908.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's ITE arms are
 * the second-argument select: the record's word at +8
 * when its byte at +30 is 0xFF, else record + 0x20.
 * Returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264d80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08364908(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    uint32_t rec = *(volatile uint32_t *)(uintptr_t)0x1423FA94u;
    while (rec != 0) {
        uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 30);
        uint32_t w8 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)rec + 8);
        uint32_t sel = (b == 0xFFu) ? w8 : rec + 0x20u;
        ext_08264d80(rec, sel, b, w8);
        rec = *(volatile uint32_t *)((uint8_t *)(uintptr_t)rec + 4);
    }
    return 0;
}
