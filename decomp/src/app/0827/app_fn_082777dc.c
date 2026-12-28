/*
 * app_fn_082777DC -- S865 stock function at 0x082777dc.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: a record is built inside
 * the frame (including a self-pointer at frame + 1003),
 * frame + 996 is passed to the first callee and
 * frame + 1000 to the third, and the third callee's
 * result is staged at frame + 988 and reloaded as the
 * return value. All stores are transcribed in the
 * render's order.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082777dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint16_t *)(_frame + 1000) = (uint16_t)0x0C1Cu;
    *(volatile uint8_t *)(_frame + 1002) = (uint8_t)0x00000004u;
    uint32_t inner = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000014u;
    *(volatile uint16_t *)(_frame + 996) = (uint16_t)a0;
    *(volatile uint16_t *)(_frame + 998) = (uint16_t)a1;
    *(volatile uint32_t *)(_frame + 1003) = inner;
    ext_082832d0(a0, a1, a2, inner);
    *(volatile uint32_t *)(_frame + 976) = a1;
    ext_081fc2e4(0x0830F803u, 0x060471DBu, 0x00000002u, a0);
    uint32_t w = ext_0826bfb0((uint32_t)(uintptr_t)(_frame + 976) + 0x00000018u,
                              0u, 0x08276C1Du, a0);
    *(volatile uint32_t *)(_frame + 988) = w;
    ext_082832ec(w, 0u, 0x08276C1Du, a0);
    return *(volatile uint32_t *)(_frame + 988);
}
