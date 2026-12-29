/*
 * app_fn_08346874 -- S865 stock function at 0x08346874.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame array is retained on the claim path: the
 * first claim call receives _frame + 988 (the render's
 * saved-a1 slot) and the word there is read back for the
 * second claim call. The bit is the render's own shift
 * expression 1 << (a0 & 0xFF), transcribed verbatim.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08345bb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08345bb6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366848(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08346874(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint32_t *)(_frame + 988) = a1;
    uint32_t bit = 1u << (a0 & 0xFFu);
    uint32_t ret = a0;
    if (a0 > 0x1Fu)
        ret = ext_08366848(0x0832E881u, 0x0832E894u, 0x37Cu, a3);
    uint32_t w = *(volatile uint32_t *)(uintptr_t)0x04024B70u;
    if ((bit & w) != 0) {
        uint32_t cur = *(volatile uint32_t *)((uint8_t *)(uintptr_t)
                                              0x142087BCu + (a0 << 2));
        if (cur == a1)
            return ret;
        return ext_08366848(0x0832E881u, 0x0832E894u, 0x37Eu, cur);
    }
    ext_08345bb2((uint32_t)(uintptr_t)(_frame + 988), a1, a2, a3);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x142087BCu + (a0 << 2)) =
        a1;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x1420883Cu + a0) =
        (uint8_t)a2;
    const uint32_t M = 0xB0010000u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)M + 484) = bit;
    uint32_t w2 = *(volatile uint32_t *)(uintptr_t)0x04024B70u;
    uint32_t nb = bit | w2;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)M + 476) = nb;
    *(volatile uint32_t *)(uintptr_t)0x04024B70u = nb;
    uint32_t fw = *(volatile uint32_t *)(_frame + 988);
    return ext_08345bb6(fw, a1, w2, M);
}
