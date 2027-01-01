/*
 * app_fn_0826C8E8 -- S865 stock function at 0x0826C8E8.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's main path
 * builds a small block in its frame at offset 1008 (two
 * bytes combined from a0, one byte from a0 + 2, and the
 * unaligned word a0 + 3 at offset +3 of the block) and
 * passes its address to ext_0826bfb0; the local array
 * below is the same construction (offsets from the array
 * base, the render's frame + 1000). The final call
 * receives each path's own register values, as written.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826c8e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    ext_082832d0(a0, a1, a2, a3);
    ext_081fc2e4(0x0830F7B1u, 0x06042624u, 0u, a3);
    uint32_t w = *(volatile uint32_t *)(uintptr_t)0x1424142Cu;
    int main_path;
    if (w == 2u) {
        uint32_t h = *(volatile uint16_t *)(uintptr_t)a0;
        main_path = h == 0x0C03u;
    } else {
        main_path = w != 0;
    }
    if (!main_path) {
        uint32_t h = *(volatile uint16_t *)(uintptr_t)a0;
        uint32_t v = ext_081fc33c(0x0830F7B1u, 0x060425DFu, 2u, h);
        /* OZ P1-L5B fix (ASM-AUDIT-P1K4 §4.2): stock makes
         * the final call by BL + return; the bare return
         * let GCC sibling-call it. Bind the result and
         * take a volatile post-call frame reload (P1-H
         * form) so the frame stays live across the call. */
        uint32_t _frame[4];
        _frame[0] = v;
        uint32_t res = ext_082832ec(v, 0x060425DFu, 2u, h);
        (void)*(volatile uint32_t *)(_frame + 0);
        return res;
    }
    uint32_t b1 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
    uint32_t b0 = *(volatile uint8_t *)(uintptr_t)a0;
    uint32_t comb = b0 | (b1 << 8);
    uint32_t p = a0 + 3u;
    uint32_t b2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 2);
    uint8_t abuf[20];
    for (volatile uint8_t *zp = abuf; zp < abuf + 20; zp++) *zp = 0;
    *(uint32_t *)(abuf + 0) = a0;
    *(uint32_t *)(abuf + 4) = a1;
    *(uint32_t *)(abuf + 8) = a2;
    *(uint32_t *)(abuf + 12) = a3;
    *(uint16_t *)(abuf + 8) = (uint16_t)comb;
    abuf[10] = (uint8_t)b2;
    *(uint32_t *)(abuf + 11) = p;
    uint32_t abufaddr = (uint32_t)(uintptr_t)abuf;
    uint32_t v = ext_0826bfb0(abufaddr + 8u, 0u, 0u, b2);
    /* OZ P1-L5B fix (ASM-AUDIT-P1K4 §4.2): same P1-H form
     * on the main path's final call — bind the result and
     * reload the local block volatilely after the call. */
    uint32_t res = ext_082832ec(v, 0u, 0u, b2);
    (void)*(volatile uint32_t *)(abuf + 0);
    return res;
}
