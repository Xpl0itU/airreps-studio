/*
 * app_fn_083652C8 -- S865 stock function at 0x083652c8.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08364e74(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_083652c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    const uint32_t b = 0x04025B98u;
    uint32_t mode = *(volatile uint8_t *)(uintptr_t)(b + 340u);
    /* OC fix (NX R3 F22): the entry guards were inverted.
     * Stock exits when bit 0x20 is CLEAR (lsls #0x1a; bpl
     * at 0x083652D2) and likewise when bit 0x80 is clear;
     * the body runs only with both bits set. */
    if (!(mode & 0x20u)) return a0;
    if (!(mode & 0x80u)) return a0;
    uint32_t obj = *(volatile uint32_t *)(uintptr_t)(b + 556u);
    uint32_t x = *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 184);
    uint32_t y = *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 176);
    if (x == y) return a0;
    uint32_t hdrp = *(volatile uint32_t *)(uintptr_t)(b + 736u);
    uint32_t hp = hdrp + *(volatile uint16_t *)(uintptr_t)hdrp;
    uint32_t old16 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)hp + 16);
    /* OC fix (NX R3 F23): the 0x08364E74 call at
     * 0x083652F4 receives r2 = x (loaded at 0x083652DC,
     * never rewritten), not x - y. */
    ext_08364e74(3u, a1, x, *(volatile uint16_t *)(uintptr_t)hdrp);
    uint32_t y2 = *(volatile uint32_t *)(
        (uint8_t *)(uintptr_t)*(volatile uint32_t *)(uintptr_t)(b + 556u)
        + 176);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)hp + 8) = y2;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)hp + 12)
        = (y2 + 0x40u) & ~0xF0000000u;
    uint32_t obj2 = *(volatile uint32_t *)(uintptr_t)(b + 556u);
    uint32_t n16 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)obj2 + 192);
    uint32_t b31 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)hp + 31);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)hp + 16) = (uint16_t)n16;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)hp + 32) = 7u;
    uint32_t nb31 = (b31 | ~7u) & ~1u;
    uint32_t b33 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)hp + 33);
    int ne = (n16 != old16);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)hp + 31) = (uint8_t)nb31;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)hp + 33)
        = (uint8_t)(b33 & ~7u);
    if (ne) *(volatile uint8_t *)(uintptr_t)(b + 852u) = 1u;
    uint32_t b31b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)hp + 31)
        & ~2u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)hp + 31) = (uint8_t)b31b;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)hp + 30)
        = *(volatile uint8_t *)(uintptr_t)(b + 0x100Du);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)hp + 18) = 0xFFu;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)hp + 19) = 0xFFu;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)hp + 20) = 0xFFu;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)hp + 21) = 0xFFu;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)hp + 22) = 0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)hp + 23) = 0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)hp + 24) = 0xFFu;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)hp + 25) = 0xFFu;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)hp + 26) = 0xFFu;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)hp + 27) = 0xFFu;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)hp + 28) = 0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)hp + 29) = 0u;
    uint32_t obj3 = *(volatile uint32_t *)(uintptr_t)(b + 556u);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj3 + 184)
        = *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj3 + 176);
    return a0;
}
