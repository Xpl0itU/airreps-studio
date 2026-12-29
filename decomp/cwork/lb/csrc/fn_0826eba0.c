/*
 * app_fn_0826EBA0 -- S865 stock function at 0x0826eba0.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame pair at _frame + 992 is a
 * stack-passed descriptor written immediately
 * before the ext_0826e720 call, so the frame and
 * its stores stay.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826e720(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826ea28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08270990(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282f24(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282f54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0826eba0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    ext_082832d0(a0, a1, a2, a3);
    uint32_t t = ext_0826ea28(a0, a1, a2, a3);
    if (t == 0) {
        ext_082832ec(t, a1, a2, a3);
        return 0x03FFFFF1u;
    }
    uint32_t seven = a1 + 5u;
    ext_08283798(t + 0x1Du, a1 + 3u, 2u, a3);
    ext_08282f24(t + 9u, seven, 2u, a3);
    uint32_t w = ext_08282f54(seven, seven, 2u, a3);
    uint32_t code;
    if (w == 0) {
        code = 0x15u;
    } else {
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 5)
            = *(volatile uint16_t *)((uint8_t *)(uintptr_t)t + 21);
        code = 7u;
    }
    *(volatile uint32_t *)(_frame + 992) = 0x20050000u;
    *(volatile uint32_t *)(_frame + 996) = 0x0826E915u;
    uint32_t r = ext_0826e720(a0, a1, code, 8u);
    uint32_t u = ext_08270990(0u, a1, code, 8u);
    ext_082832ec(u, a1, code, 8u);
    return r;
}
