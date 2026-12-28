/*
 * app_fn_0828F704 -- S865 stock function at 0x0828f704.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the main-path callee
 * receives frame + 1012 holding the shifted byte, so the
 * render's zeroing prelude stays; the dead saves are
 * dropped. The ITE arms are the second-argument select
 * (2 when a2 <= 0x102 unsigned, else 0xC).
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828f420(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0828f704(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    if (a1 == 0x3Fu) {
        ext_081fc310(0x0830F7D5u, 0x06034F85u, 1u, a1);
        ext_081fc7fc(0u, 0x060E280Cu + 0x57u, 0x060E280Cu, 0x7C7u);
        return 0x03FFFFF1u;
    }
    uint32_t p = a1 + a0;
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 48);
    uint32_t sh = b >> 2;
    *(volatile uint32_t *)(_frame + 1012) = sh;
    uint32_t sel = (a2 <= 0x102u) ? 2u : 0xCu;
    return ext_0828f420(a0, sel, (uint32_t)(uintptr_t)(_frame + 1012), sh);
}
