/*
 * app_fn_082AEAE2 -- S865 stock function at 0x082aeae2.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's frame slot for
 * a3 is a plain spill (never passed by pointer), so it is
 * a local here. The sh_lsl sign tests are bit 2 of the
 * byte at p + 159.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cf5e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082aeae2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t p = ext_082d0ab0(a0, a1, a2, a3);
    uint32_t b158 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 158);
    uint32_t b159 = 0;
    uint32_t mode = 2;
    uint32_t arg3 = 0;
    if (b158 != 0) {
        b159 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 159);
        arg3 = b159;
        if ((b159 & 4u) != 0)
            mode = 3;
    }
    uint32_t q = ext_082cf5e8(a0, a3, mode, arg3);
    if (q == 0)
        return 0;
    uint32_t len = *(volatile uint16_t *)(uintptr_t)q;
    uint32_t end = len + q;
    uint32_t tag;
    uint32_t b158b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 158);
    int full = 0;
    if (b158b != 0) {
        uint32_t b159b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p
                                               + 159);
        if ((b159b & 4u) != 0)
            full = 1;
    }
    if (full) {
        tag = 0x11u;
        *(volatile uint8_t *)(uintptr_t)end = (uint8_t)tag;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)end + 1) = (uint8_t)a1;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)end + 2) = (uint8_t)a2;
    } else {
        tag = 0xDu;
        *(volatile uint8_t *)(uintptr_t)end = (uint8_t)tag;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)end + 1) = (uint8_t)a2;
    }
    ext_082d11a0(q, 2u, tag, end);
    return 1;
}
