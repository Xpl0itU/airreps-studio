/*
 * app_fn_081E5378 -- S865 stock function at 0x081e5378.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is a working buffer: the argument
 * struct at _frame + 992 and the byte payload at
 * _frame + 1004 are passed to the callees by
 * pointer, so the frame and its stores stay.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081dd958(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305498(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e5378(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    *(volatile uint32_t *)(_frame + 992) = a0;
    *(volatile uint32_t *)(_frame + 996) = a1;
    uint32_t o = ext_08305498((uint32_t)(uintptr_t)(_frame + 992), a1, a2, a3);
    uint32_t f20 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)o + 20);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)o + 20) = f20 + 0x76Cu;
    uint32_t f16 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)o + 16);
    uint32_t r1v = f20 - 0x78u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)o + 16) = f16 + 1u;
    if (r1v > 0x7Fu) return 0;
    *(volatile uint8_t *)(_frame + 1010) = (uint8_t)(f20 + 0x788u);
    *(volatile uint8_t *)(_frame + 1008) = (uint8_t)(f16 + 1u);
    *(volatile uint8_t *)(_frame + 1007)
        = (uint8_t)*(volatile uint32_t *)((uint8_t *)(uintptr_t)o + 12);
    *(volatile uint8_t *)(_frame + 1006)
        = (uint8_t)*(volatile uint32_t *)((uint8_t *)(uintptr_t)o + 8);
    *(volatile uint8_t *)(_frame + 1005)
        = (uint8_t)*(volatile uint32_t *)((uint8_t *)(uintptr_t)o + 4);
    *(volatile uint8_t *)(_frame + 1004)
        = (uint8_t)*(volatile uint32_t *)(uintptr_t)o;
    *(volatile uint8_t *)(_frame + 1009)
        = (uint8_t)*(volatile uint32_t *)((uint8_t *)(uintptr_t)o + 24);
    *(volatile uint16_t *)(_frame + 1012) = 0u;
    uint32_t tail = *(volatile uint32_t *)((uint8_t *)(uintptr_t)o + 32);
    *(volatile uint32_t *)(uintptr_t)0x14230344u = tail;
    uint32_t flag = *(volatile uint8_t *)(uintptr_t)0x14230341u;
    if (flag != 0) return 1;
    uint32_t t = ext_081dd958((uint32_t)(uintptr_t)(_frame + 992) + 0x0Cu,
                              r1v, tail, flag);
    if (t != 0) return 0;
    *(volatile uint8_t *)(uintptr_t)0x14230341u = 1u;
    return 1;
}
