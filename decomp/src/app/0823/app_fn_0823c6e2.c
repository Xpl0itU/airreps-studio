/*
 * app_fn_0823C6E2 -- S865 stock function at 0x0823c6e2.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record base
 * (frame + 892) is passed to every callee, and the word at
 * frame + 884 (the entry a3, stored before the first call)
 * is reloaded after that call as the second call's second
 * argument. The trailing callee's argument registers are
 * path-dependent and are tracked explicitly in v1/v2.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823bdb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823bdbc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823bdc8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823c564(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823c5de(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823c6e2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t base = (uint32_t)(uintptr_t)(_frame + 880) + 0x0000000Cu;
    *(volatile uint32_t *)(_frame + 884) = a3;
    ext_0823bdb4(base, a1, a2, a3);
    uint32_t v1 = *(volatile uint32_t *)(_frame + 884);
    uint32_t v2 = a2;
    uint32_t res = ext_0823bdc8(base, v1, v2, a3);
    if (res == 0) {
        v1 = a0;
        v2 = a1;
        res = ext_0823c564(base, v1, v2, a3);
        if (res == 0) {
            v1 = a2;
            res = ext_0823c5de(base, v1, v2, a3);
        }
    }
    ext_0823bdbc(base, v1, v2, a3);
    return res;
}
