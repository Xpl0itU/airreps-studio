/*
 * app_fn_082110E0 -- S865 stock function at 0x082110e0.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record at frame + 984
 * is built in place, the stored pointer at frame + 988 is
 * reloaded for the third callee, and frame addresses are
 * passed to four callees. The return value is 1 on the
 * full path and 0 on both early exits.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e4b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e5d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ec04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210878(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210eaa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212ec4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288c94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082110e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t v = ext_08212ec4(a0, a1, a2, a3);
    if (v == 0 || a0 > 0x0000000Fu)
        return 0;
    ext_0820ec04(*(volatile uint32_t *)((uint8_t *)(uintptr_t)v + 164),
                 a0, a2, a3);
    uint32_t mask = a0 | ~0x0000000Fu;
    *(volatile uint32_t *)(_frame + 988) = v + 0x00000008u;
    *(volatile uint8_t *)(_frame + 992) = (uint8_t)mask;
    ext_08210878(v + 0x00000008u, a0, a2, mask);
    ext_08210eaa(*(volatile uint32_t *)(_frame + 988),
                 (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u,
                 0x00000001u, mask);
    *(volatile uint32_t *)(_frame + 996) = 0u;
    *(volatile uint32_t *)(_frame + 1000) = 0u;
    *(volatile uint32_t *)(_frame + 1004) = 0u;
    uint32_t s = ext_0820e5d4(a0,
                 (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u,
                 0x00000001u, 0u);
    uint32_t rec = (uint32_t)(uintptr_t)(_frame + 984) + 0x0000000Cu;
    ext_083062e0(rec, 0x0000000Cu, 0x08310984u, s);
    uint32_t w = ext_0820e4b2(rec, 0x0000000Cu, 0x08310984u, s);
    ext_08288c94(*(volatile uint32_t *)((uint8_t *)(uintptr_t)v + 4),
                 rec, w & 0xFFFFu, s);
    return 1;
}
