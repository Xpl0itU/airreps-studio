/*
 * app_fn_0820C460 -- S865 stock function at 0x0820c460.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained with the render's zeroing
 * prelude over [0, 1024) only: the record at frame + 984
 * is passed to the second callee (as frame + 992), the
 * a2 slot at frame + 992 is reloaded for the third call,
 * and the stack-argument halfword at frame + 1024 is read
 * verbatim, never modelled. The a3 == 0 tail loads the
 * saved low byte of a3, which is 0 on that path.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082650c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0820c460(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t s = *(volatile uint16_t *)(_frame + 1024);
    *(volatile uint32_t *)(_frame + 984) = a3;
    *(volatile uint32_t *)(_frame + 988) = s;
    *(volatile uint32_t *)(_frame + 992) = a2;
    ext_08309260(0x08338940u, 0x06070CA5u, 3u, a0);
    uint32_t ret = 0;
    if (a1 == 0 && a0 == 0) {
        uint32_t t = ext_082650c8(7u, (uint32_t)(uintptr_t)(_frame + 992),
                                  3u, a0);
        if (t == 0 && a3 != 0) {
            uint32_t w = *(volatile uint32_t *)(_frame + 992);
            ext_08309de0(a2, w + s, a3, a0);
            ret = a3;
        }
    }
    return ret;
}
