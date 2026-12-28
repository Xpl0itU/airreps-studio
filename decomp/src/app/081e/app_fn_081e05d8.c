/*
 * app_fn_081E05D8 -- S865 stock function at 0x081e05d8.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame array is retained: the render overwrites its
 * first two save slots with the table {4, 0x16} and the
 * loop reads entries back from the frame (the third slot
 * still holds a2). The loop is unrolled here: entry 0x16
 * is skipped by the render's own test, and index 2 takes
 * the special arm. Call arguments that flow through the
 * render's registers across blocks are tracked as c1/c2/c3
 * exactly as they flow. The bit tests are the sign bits of
 * (word << 30), i.e. bit 1 of each tested word.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081df5e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081df604(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081df6e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e18ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e05d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint32_t *)(_frame + 992) = a2;
    if (a1 == 0)
        return a0;
    if (a2 == 0)
        return a0;
    if (*(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4) != 0)
        return a0;
    if ((*(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 260) & 0x300u)
        == 0)
        return a0;
    const uint32_t G = 0x1420A904u;
    *(volatile uint32_t *)(_frame + 984) = 4u;
    *(volatile uint32_t *)(_frame + 988) = 0x16u;
    uint32_t w272 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 272);
    uint32_t c1 = 0x16u, c2 = a2, c3 = w272;
    if ((w272 & 2u) == 0) {
        ext_081df6e0(1u, 0x11u, a2, w272);
        ext_08309260(0x08339318u, 0x06012F1Au, 1u, 0x11u);
        c1 = 0x06012F1Au;
        c2 = 1u;
        c3 = 0x11u;
    }
    uint32_t w336 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 336);
    c3 = w336;
    if ((w336 & 2u) == 0) {
        uint32_t t = ext_081df5e0(0x15u, c1, w336 << 30, w336);
        if (t == 0) {
            ext_08309260(0x08339318u, 0x06012F55u, t, w336);
            ext_081e18ac(3u, 1u, t, w336);
        }
        ext_081df604(1u, 0x15u, a2, w336);
        c1 = 0x15u;
        c2 = a2;
        c3 = w336;
    }
    uint32_t ret = a0;
    /* loop index 0: entry value 4 */
    uint32_t e0 = *(volatile uint32_t *)(_frame + 984);
    if (e0 != 0x16u) {
        uint32_t t = ext_081df5e0(e0, c1, c2, c3);
        ret = t;
        if (t != 0) {
            uint32_t w2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)G
                                                 + (e0 << 4));
            if ((w2 & 2u) == 0) {
                ext_081df6e0(1u, e0, a2, w2);
                ret = ext_08309260(0x08339318u, 0x06012F8Au, 1u, e0);
            }
        }
    }
    /* loop index 1: entry value 0x16, skipped by the render's test */
    /* loop index 2: special arm */
    uint32_t w32 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 32);
    uint32_t w0 = *(volatile uint32_t *)(uintptr_t)G;
    uint32_t m = (w32 | w0) & 2u;
    if (m != 0)
        return ret;
    ext_081df604(1u, 2u, a2, w0);
    ext_081df604(1u, m, a2, w0);
    return ext_08309260(0x08339318u, 0x06012FCDu, m, w0);
}
