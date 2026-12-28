/*
 * app_fn_082207CC -- S865 stock function at 0x082207cc.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the first callee receives
 * frame + 1004 holding a2 and the code reloads that slot
 * after the call into the record at frame + 988, so the
 * render's zeroing prelude stays; the dead saves are
 * dropped. The return is the render's IT arm: 0 when the
 * callee returned 0, else 0x03FFFFF1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e63e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082207cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 6);
    *(volatile uint32_t *)(_frame + 1004) = a2;
    uint32_t t = ext_081e63e0(b + 0x1860u, a1,
                              (uint32_t)(uintptr_t)(_frame + 1004), a3);
    uint32_t slot = *(volatile uint32_t *)(_frame + 1004);
    *(volatile uint32_t *)(_frame + 988) = t;
    *(volatile uint32_t *)(_frame + 992) = slot;
    b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 6);
    *(volatile uint32_t *)(_frame + 984) = b;
    ext_08309260(0x08338C88u, 0x06083E2Fu, 4u, a0);
    return (t == 0) ? 0u : 0x03FFFFF1u;
}
