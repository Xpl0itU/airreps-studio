/*
 * app_fn_0820C2A0 -- S865 stock function at 0x0820c2a0.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained with its
 * entry stores and the +992 store, as the render performs
 * them. It logs through ext_08309260, returns 0 when a1
 * is zero or a0 is nonzero, returns 1 when a3 is zero,
 * and otherwise runs ext_082663fc, stores its low byte at
 * a2, logs again and returns 1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082663fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0820c2a0(uint32_t arg0, uint32_t arg1, uint32_t out, uint32_t arg3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 992) = arg0;
    *(uint32_t *)(_frame + 996) = arg1;
    *(uint32_t *)(_frame + 1000) = out;
    *(uint32_t *)(_frame + 992) = arg3;

    ext_08309260(0x08338924u, 0x06070A24u, 2, arg0);
    if (arg1 == 0)
        return 0;
    if (arg0 != 0)
        return 0;
    if (arg3 == 0)
        return 1;
    uint32_t v = ext_082663fc(arg0, arg1, 2, arg0);
    *(volatile uint8_t *)(uintptr_t)out = (uint8_t)v;
    ext_08309260(0x08338924u, 0x06070A75u, 1, v);
    return 1;
}
