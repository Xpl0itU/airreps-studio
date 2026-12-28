/*
 * app_fn_0822BAA8 -- S865 stock function at 0x0822baa8.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained with its
 * entry stores and the descriptor stores, as the render
 * performs them. It runs ext_0822ae5c, then, when the
 * word at 0x142353B4 + 36 is set, runs ext_081ec070 on
 * its +8 word (0 when that fails, 0xFFFFFFFF when it
 * succeeds); a zero word also yields 0xFFFFFFFF. It
 * records (a1, result) in the frame descriptor, logs
 * through ext_08309260 and returns the code.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ec070(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822ae5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0822baa8(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg2; (void)arg3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1000) = arg0;
    *(uint32_t *)(_frame + 1004) = arg1;

    uint32_t p = *(volatile uint32_t *)(uintptr_t)(0x142353B4u + 36);
    ext_0822ae5c(arg0, arg1 & 0xFFFFu, 0x08311698u, 0x142353B4u);
    uint32_t res = p;
    uint32_t code = 0xFFFFFFFFu;
    if (p != 0) {
        uint32_t v = ext_081ec070(*(volatile uint32_t *)(uintptr_t)(p + 8),
                                  arg0, arg1, 0x142353B4u);
        res = v;
        code = (v != 0) ? 0xFFFFFFFFu : 0;
    }
    *(uint32_t *)(_frame + 1000) = arg1;
    *(uint32_t *)(_frame + 1004) = res;
    ext_08309260(0x08339024u, 0x060916BDu, 3, p);
    return code;
}
