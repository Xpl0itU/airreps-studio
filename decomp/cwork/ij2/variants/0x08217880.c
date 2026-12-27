/*
 * app_fn_08217880 -- S865 stock function at 0x08217880.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is a working buffer: the cell at
 * _frame + 1004 is passed to ext_082186b8 by
 * pointer and a descriptor is built at
 * _frame + 984, so the frame and its stores stay.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082186b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08291c90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08217880(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    *(volatile uint32_t *)(_frame + 1004) = a0;
    uint32_t v = ext_082186b8(1u, (uint32_t)(uintptr_t)(_frame + 984) + 0x14u,
                              a2, a3);
    uint32_t code = v;
    if (v != 0) {
        uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)v + 10) & 2u;
        if (h != 0) {
            uint32_t sel = (a1 != 0) ? 0x4Cu : 0x4Bu;
            code = ext_08291c90(*(volatile uint32_t *)(_frame + 1004), sel,
                                0u, a3);
        }
    }
    *(volatile uint32_t *)(_frame + 984)
        = *(volatile uint32_t *)(_frame + 1004);
    *(volatile uint32_t *)(_frame + 988) = v;
    *(volatile uint32_t *)(_frame + 992) = code;
    ext_08309260(0x08339484u, 0x0607A996u, 4u, a1);
    return code;
}
