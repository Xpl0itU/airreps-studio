/*
 * app_fn_0829F638 -- S865 stock function at 0x0829f638.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's frame stores
 * are dead saves, so the frame is dropped. Returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0829f638(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t len = *(volatile uint16_t *)(uintptr_t)a0;
    uint32_t end = len + a0;
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)end - 3);
    uint32_t t = ext_082d0ab0(b, a1, a2, end);
    if (t == 0)
        ext_08267dd4(0x0832E881u, 0x0832EE9Au, 0x546u, end);
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x14242DCCu
                                        + 56);
    if (w == 0)
        ext_08267dd4(0x0832E881u, 0x0832EE9Au, 0x547u, w);
    ext_082d0d90(t, 0u, a0, w);
    return 0;
}
