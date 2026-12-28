/*
 * app_fn_081FF6D4 -- S865 stock function at 0x081ff6d4.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The frame is retained: the
 * walk builds a small record at frame + 984 whose pointer
 * (frame + 988) and header word (frame + 996) the two
 * callees consume, so the render's zeroing prelude stays;
 * the dead saves are dropped. Returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ff3cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081ff6d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t head = *(volatile uint32_t *)(uintptr_t)0x14231F50u;
    if (head == 0) {
        ext_08309260(0x08338C50u, 0x0605FDF8u, 0u, a3);
        return 0;
    }
    ext_08309260(0x08338C50u, 0x0605FE39u, 0u, a3);
    uint32_t node = *(volatile uint32_t *)((uint8_t *)(uintptr_t)head + 8);
    while (node != 0) {
        uint32_t nxt = node + 0xCu;
        int build = 1;
        if (a0 != 0) {
            uint32_t t = ext_0820c214(nxt, a0, 6u, head);
            if (t != 0)
                build = 0;
        }
        if (build) {
            uint32_t rec = (uint32_t)(uintptr_t)(_frame + 988);
            ext_0820c1e6(rec, nxt, 6u, head);
            *(volatile uint32_t *)(_frame + 996) = 0xFFFFFFFFu;
            ext_081ff3cc(rec, nxt, 6u, head);
        }
        node = *(volatile uint32_t *)(uintptr_t)node;
    }
    return 0;
}
