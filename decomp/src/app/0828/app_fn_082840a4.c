/*
 * app_fn_082840A4 -- S865 stock function at 0x082840a4.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record at frame + 976
 * is built in place and its address (frame + 988) is
 * passed to the two middle callees, and the normalised
 * result is stored back into the record and returned, as
 * the render leaves it.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283fe4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082840a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    ext_082832d0(a0, a1, a2, a3);
    *(volatile uint32_t *)(_frame + 996) = 0x08283941u;
    *(volatile uint32_t *)(_frame + 1004) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    *(volatile uint16_t *)(_frame + 1000) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 4);
    *(volatile uint32_t *)(_frame + 1012) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 12);
    uint32_t rec = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Cu;
    ext_08283798(rec, *(volatile uint32_t *)(uintptr_t)a0, 0x00000006u,
                 *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 12));
    uint32_t v = ext_08283fe4(rec,
                              *(volatile uint32_t *)(uintptr_t)a0,
                              0x00000006u,
                              *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0
                                                     + 12));
    uint32_t res = (v == 0x03FFFFF9u) ? 0u : v;
    *(volatile uint32_t *)(_frame + 980) = res;
    ext_082832ec(res, *(volatile uint32_t *)(uintptr_t)a0, 0x00000006u,
                 0x03FFFFF9u);
    return *(volatile uint32_t *)(_frame + 980);
}
