/*
 * app_fn_0827D4C0 -- S865 stock function at 0x0827d4c0.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is a working buffer: the descriptor
 * at _frame + 976 is passed to ext_0827c2b0 by
 * pointer, so the frame and its stores stay. The
 * argument registers are tracked explicitly
 * (r1v/r2v/r3v) across both phases and the loop,
 * as the render leaves values in them.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827c2b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281af0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281b34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281b4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
static inline __attribute__((always_inline)) void b34pair(uint32_t self, uint32_t r8v, uint32_t a1v,
                    uint32_t r2v, uint32_t r3v)
{
    uint32_t g1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)self + 52);
    ext_08281b34(g1 - 4u, a1v, r2v, r3v);
    uint32_t g2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)self + 52);
    ext_08281b34(g2 - 6u, (r8v - g1) & 0xFFFFu, r2v, r3v);
}
uint32_t fn_0827d4c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    uint32_t self = a0;
    uint32_t r1v = a1, r2v = a2, r3v = a3;
    uint32_t f56 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)self + 56);
    if (f56 != 0) {
        uint32_t flag = (*(volatile uint8_t *)(
            (uint8_t *)(uintptr_t)f56 - 2) != 0) ? 1u : 0u;
        *(volatile uint8_t *)(_frame + 988) = (uint8_t)flag;
        uint32_t t1 = ext_08281b4c(f56 - 4u, r1v, r2v, flag);
        *(volatile uint32_t *)(_frame + 984) = t1;
        *(volatile uint32_t *)(_frame + 980)
            = *(volatile uint32_t *)((uint8_t *)(uintptr_t)self + 56);
        uint32_t res = ext_0827c2b0(self, 0x36u,
                                    (uint32_t)(uintptr_t)(_frame + 976) + 4u,
                                    *(volatile uint32_t *)(
                                        (uint8_t *)(uintptr_t)self + 56));
        if (res == 0x03FFFFF2u) return res;
        if (res != 0) {
            ext_082824b0(0u,
                         *(volatile uint32_t *)(
                             (uint8_t *)(uintptr_t)self + 56) - 0x1Cu,
                         0x0832CCEDu, 0x314u);
            r1v = *(volatile uint32_t *)((uint8_t *)(uintptr_t)self + 56)
                - 0x1Cu;
            r2v = 0x0832CCEDu;
        } else {
            r1v = 0x36u;
            r2v = (uint32_t)(uintptr_t)(_frame + 976) + 4u;
        }
        r3v = 0;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)self + 56) = 0u;
    }
    uint32_t cur = *(volatile uint32_t *)((uint8_t *)(uintptr_t)self + 52);
    if (cur == 0) return cur;
    uint32_t r7 = ext_08281b4c(cur - 4u, r1v, r2v, r3v);
    uint32_t cur2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)self + 52);
    uint32_t t2 = ext_08281b4c(cur2 - 6u, r1v, r2v, r3v);
    uint32_t r8 = cur2 + t2;
    uint32_t r5;
    for (;;) {
        if (r7 == 0) {
            ext_082824b0(r7,
                         *(volatile uint32_t *)(
                             (uint8_t *)(uintptr_t)self + 52) - 0x1Cu,
                         0x0832CCEDu, 0x358u);
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)self + 52) = r7;
            return r7;
        }
        uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)self + 70);
        uint32_t s = r7 + 4u;
        uint32_t len, mode;
        if (h >= s) {
            len = r7;
            mode = 2u;
        } else {
            len = (h - 4u) & 0xFFFFu;
            mode = 3u;
        }
        uint32_t r9 = ext_08281af0(0u, len + 9u, r2v, s);
        uint32_t r10 = r9 + 9u;
        if (r9 == 0) {
            b34pair(self, r8, r7, r2v, s);
            return 0x03FFFFF2u;
        }
        ext_08309de0(r10, r8, len, s);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)r9 + 8) = (uint8_t)mode;
        uint32_t fb = *(volatile uint8_t *)(
            (uint8_t *)(uintptr_t)*(volatile uint32_t *)(
                (uint8_t *)(uintptr_t)self + 52) - 2);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)r9 + 7) = (uint8_t)fb;
        ext_08281b34(r9 + 5u, len, len, fb);
        *(volatile uint32_t *)(_frame + 980) = r10;
        *(volatile uint32_t *)(_frame + 984) = len;
        uint32_t fb2 = *(volatile uint8_t *)(
            (uint8_t *)(uintptr_t)*(volatile uint32_t *)(
                (uint8_t *)(uintptr_t)self + 52) - 2);
        uint32_t flag2 = (fb2 != 0) ? 1u : 0u;
        *(volatile uint8_t *)(_frame + 988) = (uint8_t)flag2;
        uint32_t res2 = ext_0827c2b0(self, 0x36u,
                                     (uint32_t)(uintptr_t)(_frame + 976)
                                         + 4u,
                                     flag2);
        uint32_t diff = (r7 - len) & 0xFFFFu;
        r7 = diff;
        r8 = r8 + len;
        r5 = res2;
        r2v = (uint32_t)(uintptr_t)(_frame + 976) + 4u;
        if (res2 == 0) continue;
        if (res2 == 0x03FFFFF2u) {
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)self + 56) = r10;
            b34pair(self, r8, diff, r2v, flag2);
            return r5;
        }
        ext_082824b0(0u, r9 - 0x13u, 0x0832CCEDu, 0x34Fu);
        ext_082824b0(0u,
                     *(volatile uint32_t *)(
                         (uint8_t *)(uintptr_t)self + 52) - 0x1Cu,
                     0x0832CCEDu, 0x350u);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)self + 52) = 0u;
        return r5;
    }
}
