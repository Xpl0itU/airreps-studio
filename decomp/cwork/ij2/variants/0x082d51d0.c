/*
 * app_fn_082D51D0 -- S865 stock function at 0x082d51d0.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is retained for its stack-argument
 * reads at _frame + 1024 (a pointer) and
 * _frame + 1028 (a byte); the prelude zeroes only
 * the first 1024 bytes, as in the render.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d51d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    uint32_t arg5 = *(volatile uint32_t *)(_frame + 1024);
    uint32_t dst = 0x28u * a0 + 0x04025B98u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 3800)
        = *(volatile uint32_t *)(uintptr_t)arg5;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 3804)
        = *(volatile uint16_t *)((uint8_t *)(uintptr_t)arg5 + 4);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 3776)
        = *(volatile uint32_t *)(uintptr_t)a3;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 3780)
        = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a3 + 4);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 3813)
        = *(volatile uint8_t *)(_frame + 1028);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 3792)
        = *(volatile uint32_t *)(uintptr_t)a2;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 3796)
        = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a2 + 4);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 3784)
        = *(volatile uint32_t *)(uintptr_t)a1;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 3788)
        = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 4);
    return dst;
}
