/*
 * app_fn_0828F67C -- S865 stock function at 0x0828f67c.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame array is retained: on the accept path the
 * record at _frame + 992 is written and its address + 12
 * is passed to the final call. On the reject path the
 * render's frame stores are dead and the path is just the
 * log call and the constant return.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828e7c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828f420(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0828f67c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t b45 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 45);
    uint32_t b41 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 41);
    uint32_t b65 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 65);
    if (b45 != 1 || b65 == 0 || (b41 != 2 && b41 != 4)) {
        ext_081fc310(0x0830F7D5u, 0x06035040u, 3u, b45);
        return 0x03FFFFF1u;
    }
    if (b41 == 2) {
        uint32_t hw = *(volatile uint16_t *)((uint8_t *)(uintptr_t)
                                             0x14241904u + 8);
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 66) =
            (uint16_t)hw;
    }
    *(volatile uint32_t *)(_frame + 996) = a1;
    uint32_t hw2 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 66);
    *(volatile uint32_t *)(_frame + 992) = hw2;
    ext_081fc310(0x0830F7D5u, 0x06034FD4u, 3u, b41);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 66) = (uint16_t)a1;
    uint32_t t = ext_0828e7c0(a0 + 0x30u, 0x06034FD4u, 3u, b41);
    *(volatile uint8_t *)(_frame + 1004) = (uint8_t)t;
    *(volatile uint16_t *)(_frame + 1006) = (uint16_t)a1;
    return ext_0828f420(a0, 0xDu,
                        (uint32_t)(uintptr_t)(_frame + 992) + 12u, b41);
}
