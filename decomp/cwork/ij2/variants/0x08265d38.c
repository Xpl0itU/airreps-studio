/*
 * app_fn_08265D38 -- S865 stock function at 0x08265d38.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is a working buffer: the log calls'
 * descriptor entries are built at _frame + 944,
 * so the frame and its stores stay.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08265d24(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08265d38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a3;
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    *(volatile uint32_t *)(_frame + 944) = a2;
    *(volatile uint32_t *)(_frame + 948) = a2 + 6u;
    *(volatile uint32_t *)(_frame + 980) = a1;
    *(volatile uint32_t *)(_frame + 960) = a2 + 24u;
    *(volatile uint32_t *)(_frame + 964) = a2 + 30u;
    *(volatile uint32_t *)(_frame + 952) = a2 + 12u;
    *(volatile uint32_t *)(_frame + 956) = a2 + 18u;
    ext_08309260(0x08339414u, 0x060C1CC3u + 0x22Du, 7u, a1);
    uint32_t cell = *(volatile uint32_t *)(_frame + 980);
    ext_08265d24(cell, 0x060C1CC3u + 0x22Du, 7u, cell);
    *(volatile uint32_t *)(_frame + 944)
        = *(volatile uint32_t *)(_frame + 980);
    *(volatile uint32_t *)(_frame + 964) = a2 + 24u;
    *(volatile uint32_t *)(_frame + 968) = a2 + 30u;
    *(volatile uint32_t *)(_frame + 956) = a2 + 12u;
    *(volatile uint32_t *)(_frame + 960) = a2 + 18u;
    *(volatile uint32_t *)(_frame + 948) = a2;
    *(volatile uint32_t *)(_frame + 952) = a2 + 6u;
    ext_08309260(0x08339414u, 0x060C1CC3u + 0x287u, 8u, 3u);
    return 3;
}
