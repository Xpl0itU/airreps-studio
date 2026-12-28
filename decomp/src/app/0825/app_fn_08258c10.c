/*
 * app_fn_08258C10 -- S865 stock function at 0x08258c10.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is a working buffer: pointers into
 * it are passed to both callees and its cells are
 * reloaded afterwards, so the frame and its
 * stores stay.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e640c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a0c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08258c10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    *(volatile uint32_t *)(_frame + 1012) = 0u;
    *(volatile uint32_t *)(_frame + 1004) = a1;
    *(volatile uint8_t *)(uintptr_t)0x1423B204u = (uint8_t)a0;
    *(volatile uint8_t *)(_frame + 1011) = (uint8_t)a0;
    ext_081e640c(0xF333u, (uint32_t)(uintptr_t)(_frame + 992) + 0x13u,
                 1u, a3);
    ext_0830a0c0(1u, (uint32_t)(uintptr_t)(_frame + 992) + 0x14u, 1u, a3);
    uint32_t cell = *(volatile uint32_t *)(_frame + 1012);
    *(volatile uint32_t *)(_frame + 992) = cell;
    ext_08309260(0x08339008u, 0x060B4A4Eu, 2u,
                 *(volatile uint32_t *)(_frame + 1004));
    return 1;
}
