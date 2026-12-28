/*
 * app_fn_0825E0EC -- S865 stock function at 0x0825e0ec.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is a working buffer: fields at
 * _frame + 984/+992/+996 are read and written
 * around the calls, so the frame and its stores
 * stay.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08256ac0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0825e0ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    uint32_t slot = (uint32_t)(uintptr_t)(_frame + 984) + 8u;
    ext_082665c0(slot, 0u, 0x10u, a3);
    *(volatile uint32_t *)(_frame + 984) = a1;
    ext_08309260(0x08339008u, 0x060B97FAu, 2u, a0);
    uint32_t code = a0 - 1u;
    if (code > 3u) {
        ext_08309260(0x08339008u, 0x060B984Bu, 0u, code);
        return 0;
    }
    *(volatile uint32_t *)(_frame + 992) = a0 + 0x34u;
    if (a1 != 0) {
        uint32_t h = *(volatile uint16_t *)(_frame + 996) | 4u;
        *(volatile uint16_t *)(_frame + 996) = (uint16_t)h;
    }
    uint32_t v = ext_08256ac0(slot, 0u, 2u, code);
    uint32_t clz = v ? (uint32_t)__builtin_clz(v) : 32u;
    return clz >> 5;
}
