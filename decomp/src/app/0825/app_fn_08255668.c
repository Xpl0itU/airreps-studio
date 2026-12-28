/*
 * app_fn_08255668 -- S865 stock function at 0x08255668.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame array is retained: the record at _frame + 960
 * is passed to callees by pointer and its running offset
 * field at _frame + 996 is read and rewritten between
 * calls, in the render's order. The third call's argument
 * triple depends on whether the a2/a3 copy ran, tracked
 * here as c1/c2/c3 exactly as the render's registers flow.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c974(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08255668(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint32_t *)(_frame + 976) = a1;
    *(volatile uint32_t *)(_frame + 980) = a0;
    uint32_t n = ext_08309830(a3 + 8u, a1, a2, a3);
    if (n == 0)
        return 0x03FFFFF2u;
    *(volatile uint16_t *)(_frame + 988) = 0x53u;
    *(volatile uint32_t *)(_frame + 992) = 0u;
    *(volatile uint32_t *)(_frame + 996) = 0u;
    *(volatile uint32_t *)(_frame + 1004) = n;
    ext_08309de0(n, (uint32_t)(uintptr_t)(_frame + 980), 4u, 0u);
    uint32_t off = *(volatile uint32_t *)(_frame + 996) + 4u;
    *(volatile uint32_t *)(_frame + 996) = off;
    ext_08309de0(off + n, (uint32_t)(uintptr_t)(_frame + 976), 4u, 0u);
    off = *(volatile uint32_t *)(_frame + 996) + 4u;
    *(volatile uint32_t *)(_frame + 996) = off;
    uint32_t c1 = (uint32_t)(uintptr_t)(_frame + 976), c2 = 4u, c3 = 0u;
    if (a2 != 0 && a3 != 0) {
        ext_08309de0(off + n, a2, a3, 0u);
        c3 = *(volatile uint32_t *)(_frame + 996) + a3;
        *(volatile uint32_t *)(_frame + 996) = c3;
        c1 = a2;
        c2 = a3;
    }
    uint32_t t = ext_0820c974((uint32_t)(uintptr_t)(_frame + 988), c1, c2,
                              c3);
    *(volatile uint32_t *)(_frame + 960) =
        *(volatile uint32_t *)(_frame + 976);
    *(volatile uint32_t *)(_frame + 964) = a3;
    *(volatile uint32_t *)(_frame + 968) = t;
    uint32_t w = *(volatile uint32_t *)(_frame + 980);
    ext_08309260(0x08339008u, 0x060B0951u, 4u, w);
    ext_08309e90(n, 0x060B0951u, 4u, w);
    return t;
}
