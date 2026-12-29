/*
 * app_fn_08297EFC -- S865 stock function at 0x08297efc.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record at frame + 992
 * is built in place with the render's exact (partly
 * unaligned, overlapping) stores, and the middle callee's
 * result is parked in the record and returned, as the
 * render leaves it.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08297efc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint16_t *)(_frame + 1004) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 22);
    *(volatile uint16_t *)(_frame + 1008) = (uint16_t)0x0000FDC2u;
    *(volatile uint8_t *)(_frame + 1010) = (uint8_t)0x00000004u;
    *(volatile uint32_t *)(_frame + 1011) =
        (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    *(volatile uint16_t *)(_frame + 1006) = (uint16_t)a1;
    uint32_t self = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    ext_082832d0(a0, a1, a2, self);
    uint32_t v = ext_0826bfb0((uint32_t)(uintptr_t)(_frame + 992)
                                  + 0x00000010u,
                              0u, 0x08297D99u, self);
    *(volatile uint32_t *)(_frame + 996) = v;
    ext_082832ec(v, 0u, 0x08297D99u, self);
    return *(volatile uint32_t *)(_frame + 996);
}
