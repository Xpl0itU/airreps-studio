/*
 * app_fn_0820357C -- S865 stock function at 0x0820357c.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The frame is retained for one slot: the
 * word at _frame + 1012 starts as the entry a1, its
 * address is handed to ext_081d719c, and its final value
 * is the function's return. The other entry stores are
 * dead spills. Nonzero results from ext_081d7148 and
 * ext_081d719c each raise an ext_08309260 log line (ids
 * 0x060630F1 / 0x06063132) and switch the argument pair
 * forwarded onward; ext_081d717c closes the sequence.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d7148(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d717c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d719c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0820357c(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1012) = arg1;
    uint32_t c1 = arg1, c2 = arg2;
    if (ext_081d7148(arg0, arg1, arg2, arg3) != 0) {
        ext_08309260(0x08338C50u, 0x060630F1u, 0, arg3);
        c1 = 0x060630F1u;
        c2 = 0;
    }
    uint32_t res = ext_081d719c((uint32_t)(uintptr_t)(_frame + 1012), c1, c2, arg3);
    if (res != 0) {
        res = ext_08309260(0x08338C50u, 0x06063132u, 0, arg3);
        c1 = 0x06063132u;
        c2 = 0;
    }
    ext_081d717c(res, c1, c2, arg3);
    return *(volatile uint32_t *)(_frame + 1012);
}
