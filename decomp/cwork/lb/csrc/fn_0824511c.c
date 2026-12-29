/*
 * app_fn_0824511C -- S865 stock function at 0x0824511c.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is retained verbatim in shape: the
 * function reads its stack-passed argument bytes at
 * _frame + 1024/+1028/+1032 and passes the packed
 * bytes at _frame + 1008/+1012 by pointer.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08247060(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0824511c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    uint32_t s4 = *(volatile uint8_t *)(_frame + 1024);
    if (s4 >= 3u) s4 = 3u;
    uint32_t packed = ((a3 << 4) & 0x10u) | (s4 & 3u)
        | ((a2 << 5) & 0x20u) | ((a1 << 6) & 0x40u) | (a0 << 7);
    *(volatile uint8_t *)(_frame + 1008) = (uint8_t)packed;
    uint32_t s5 = *(volatile uint8_t *)(_frame + 1028);
    if (s5 >= 0x1Fu) s5 = 0x1Fu;
    uint32_t s6 = *(volatile uint8_t *)(_frame + 1032);
    if (s6 >= 7u) s6 = 7u;
    uint32_t packed2 = (s6 & 7u) | (s5 << 3);
    *(volatile uint8_t *)(_frame + 1012) = (uint8_t)packed2;
    ext_08247060(0x53u, (uint32_t)(uintptr_t)(_frame + 1008), 1u, packed2);
    return ext_08247060(0x54u, (uint32_t)(uintptr_t)(_frame + 1008) + 4u,
                        1u, packed2);
}
