/*
 * app_fn_0824F038 -- S865 stock function at 0x0824f038.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the descriptor at _frame + 1008 is passed to
 * ext_08309de0. A nonzero entry returns 0 at once.
 * Otherwise it builds a flags byte at _frame + 1012 from
 * the block at 0x1423AFA8 (bit 0 when the +5 byte is set,
 * bit 1 when the +0 byte is set), stores the +12 byte at
 * +1013, submits the descriptor through ext_08309de0,
 * logs the +5 byte through ext_08309260 and returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0824f038(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg2; (void)arg3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1008) = arg0;
    *(uint32_t *)(_frame + 1012) = arg1;

    if (arg0 != 0)
        return 0;
    uint32_t base = 0x1423AFA8u;
    *(uint16_t *)(_frame + 1012) = (uint16_t)arg0;
    if (*(volatile uint8_t *)(uintptr_t)(base + 5) != 0)
        *(uint8_t *)(_frame + 1012) = 1;
    if (*(volatile uint8_t *)(uintptr_t)base != 0)
        *(uint8_t *)(_frame + 1012) =
            *(uint8_t *)(_frame + 1012) | 2u;
    uint32_t b12 = *(volatile uint8_t *)(uintptr_t)(base + 12);
    *(uint8_t *)(_frame + 1013) = (uint8_t)b12;
    ext_08309de0(arg1, (uint32_t)(uintptr_t)(_frame + 1008) + 4u, 2, b12);
    ext_08309260(0x08339008u, 0x060AA55Fu, 1,
                 *(volatile uint8_t *)(uintptr_t)(base + 5));
    return 0;
}
