/*
 * app_fn_082030DC -- S865 stock function at 0x082030dc.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's frame stores
 * are its argument save area, never read back (its later
 * stores to the same slots are dead), and no frame pointer
 * escapes, so the frame is dropped. The two indirect calls
 * keep the render's function-pointer cast form. The bit
 * test mask is the render's sh_lsl(1, a0): 1 << (a0 & 0xFF)
 * for shift counts under 32, else 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082030b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082030dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    const uint32_t G = 0x14232034u;
    uint32_t head = *(volatile uint32_t *)(uintptr_t)G;
    uint32_t take = 1;
    uint32_t w = 0, mask = 0;
    if (head != 0) {
        w = *(volatile uint32_t *)(uintptr_t)head;
        mask = ((a0 & 0xFFu) < 32u) ? (1u << (a0 & 0xFFu)) : 0u;
        take = (mask & w) != 0;
    }
    if (head != 0 && !take) {
        uint32_t t = ext_082030b8(a0, a1, w, mask);
        ext_08309260(0x08338C50u, 0x06062B05u, 2u, t);
        ext_08267e20(0x06062B05u + 0x56u, 0x06062B05u, 0x17Fu, t);
        return 0xFFFFFFFFu;
    }
    uint32_t b4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 4);
    uint32_t cur = a0;
    uint32_t a3v = 0xFFu;
    if (b4 != 0xFFu) {
        cur = ext_08309260(0x08338C50u, 0x06062BEB, 2u, a0);
        a3v = a0;
    }
    uint32_t p = *(volatile uint32_t *)(uintptr_t)G;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 8) = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 12) = 0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 4) = 0xFFu;
    uint32_t res5 = 0xFFu;
    if (p != 0) {
        res5 = ext_082030b8(cur, p, 0u, a3v);
        uint32_t fn = *(volatile uint32_t *)((uint8_t *)(uintptr_t)p + 8);
        if (fn != 0)
            ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))
             (uintptr_t)fn)(res5, 0u, 0u, fn);
    }
    uint32_t tbl = 0x0830FDD8u + ((a0 + (a0 << 1)) << 3);
    *(volatile uint32_t *)(uintptr_t)G = tbl;
    ext_08309260(0x08338C50u, 0x06062C44u, 3u, res5);
    uint32_t q = *(volatile uint32_t *)(uintptr_t)G;
    uint32_t fn2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)q + 4);
    ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)fn2)
        (res5, 0u, 0u, fn2);
    return 0;
}
