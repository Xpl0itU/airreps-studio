/*
 * app_fn_081D5808 -- S865 stock function at 0x081d5808.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the first callee fills the
 * five-byte buffer at frame + 1008 and the code then reads
 * and rewrites its bytes at +1012 and +1010, so the
 * render's zeroing prelude stays; the dead saves are
 * dropped.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d1588(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4da8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d5808(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t t = ext_081d4da8(0x11Du, (uint32_t)(uintptr_t)(_frame + 1008),
                              5u, a3);
    if (t != 1)
        return t;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)0x14209954u;
    if (b >= 2) {
        uint32_t v = *(volatile uint8_t *)(_frame + 1012);
        ext_081d1588(0x102u, 0x3Fu, 5u, v >> 2);
    }
    uint32_t v2 = *(volatile uint8_t *)(_frame + 1012) & 3u;
    *(volatile uint8_t *)(_frame + 1012) = (uint8_t)v2;
    ext_081d1588(0x106u, 3u, 1u, v2);
    uint32_t v3 = *(volatile uint8_t *)(_frame + 1010);
    t = ext_081d1588(0x116u, 3u, 1u, v3);
    return t;
}
