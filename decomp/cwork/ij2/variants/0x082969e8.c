/*
 * app_fn_082969E8 -- S865 stock function at 0x082969e8.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is a working buffer: the copy target
 * at _frame + 980 is passed to the callees by
 * pointer, so the frame and its stores stay. The
 * argument registers are tracked explicitly
 * (r0v/r1v/r2v/r3v) where the copy loop and calls
 * leave values in them.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc368(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829778c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082986b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082969e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2;
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    ext_081fc2e4(0x0830F84Du, 0x060506A6u, 0u, a3);
    const uint32_t src0 = 0x0832E51Eu;
    uint32_t dst = (uint32_t)(uintptr_t)(_frame + 976) + 4u;
    uint32_t r0v = 0, r1v = 0;
    for (uint32_t s = src0; s != src0 + 0x18u; s += 8u) {
        r0v = *(volatile uint32_t *)(uintptr_t)s;
        r1v = *(volatile uint32_t *)(uintptr_t)(s + 4u);
        *(volatile uint32_t *)(uintptr_t)dst = r0v;
        *(volatile uint32_t *)(uintptr_t)(dst + 4u) = r1v;
        dst += 8u;
    }
    *(volatile uint16_t *)(uintptr_t)dst
        = *(volatile uint16_t *)(uintptr_t)(src0 + 0x18u);
    uint32_t r2v = dst;
    uint32_t r3v = 0x142419DCu;
    uint32_t flag = *(volatile uint8_t *)(uintptr_t)0x142419DCu;
    if (flag == 0) {
        r0v = ext_082986b8(r0v, r1v, r2v, r3v);
        *(volatile uint32_t *)(uintptr_t)0x142419D8u = flag;
        r3v = 0x142419D8u;
    }
    ext_08296ab0(r0v, r1v, r2v, r3v);
    uint32_t t = ext_081fc368(1u, (uint32_t)(uintptr_t)(_frame + 976) + 4u,
                              0x1Au, r3v);
    ext_0829778c(t, (uint32_t)(uintptr_t)(_frame + 976) + 4u, 0x1Au, r3v);
    return 0;
}
