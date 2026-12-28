/*
 * app_fn_0829F4E8 -- S865 stock function at 0x0829f4e8.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The two log calls overwrite
 * the render's r1/r2, so the later calls receive the
 * tracked values (0x0832EE9A / 0x49A or 0x49B after a log
 * call), exactly as rendered.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d4380(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0829f4e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    const uint32_t G = 0x14242DCCu;
    uint32_t len = *(volatile uint16_t *)(uintptr_t)a0;
    uint32_t end = len + a0;
    uint32_t tag = *(volatile uint8_t *)((uint8_t *)(uintptr_t)end - 3);
    uint32_t p = ext_082d0ab0(tag, a1, a2, end);
    uint32_t r1 = a1, r2 = a2;
    if (p == 0) {
        ext_08267dd4(0x0832E881u, 0x0832EE9Au, 0x49Au, end);
        r1 = 0x0832EE9Au;
        r2 = 0x49Au;
    }
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 56);
    if (w == 0) {
        ext_08267dd4(0x0832E881u, 0x0832EE9Au, 0x49Bu, w);
        r1 = 0x0832EE9Au;
        r2 = 0x49Bu;
    }
    uint32_t f = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 60);
    uint32_t last = f;
    if (f == 0) {
        uint32_t t = ext_082d4380(tag, r1, r2, f);
        if (t == 0)
            return 1;
        uint32_t f2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 60);
        last = f2 | 8u;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 60) =
            (uint8_t)last;
    }
    ext_08309150(a0, r1, r2, last);
    return 0;
}
