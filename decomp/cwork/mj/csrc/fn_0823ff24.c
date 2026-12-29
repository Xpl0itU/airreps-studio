/*
 * app_fn_0823FF24 -- S865 stock function at 0x0823ff24.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the entry arguments are
 * stored at frame + 1000/1004/1008, frame + 1004 is passed
 * to the second callee, and the word at frame + 1004 is
 * reloaded as the last callee's first argument. The last
 * callee's remaining argument registers are path-dependent
 * and are tracked explicitly in v1/v3.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083096d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309b70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309cb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a280(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823ff24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1000) = a0;
    *(uint32_t *)(_frame + 1004) = a1;
    *(uint32_t *)(_frame + 1008) = a2;
    uint32_t res = ext_08309b70(a0, a1, a2, a3);
    ext_08309cb0((uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u, a1, a2, a3);
    uint32_t v1 = a1;
    uint32_t head = *(volatile uint32_t *)(uintptr_t)a0;
    uint32_t v3 = head;
    if (head == 0) {
        res = 0xFFFFFFFFu;
    } else {
        v1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)head + 36);
        if (ext_083096d0(res, v1, a2, head) != 0) {
            res = 0;
        } else {
            uint32_t f = *(volatile uint32_t *)((uint8_t *)(uintptr_t)
                            *(volatile uint32_t *)(uintptr_t)a0 + 36);
            v3 = f;
            res = (uint32_t)((int64_t)f - (int64_t)res);
        }
    }
    ext_0830a280(*(volatile uint32_t *)(_frame + 1004), v1, a2, v3);
    return res;
}
