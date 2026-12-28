/*
 * app_fn_0822A510 -- S865 stock function at 0x0822a510.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the descriptor at _frame + 920 is passed to
 * ext_08227120. A null record returns the ext_08309260
 * log result (id 0x060909F3); otherwise it builds the
 * descriptor (0x02000000 at +924, the low halfword of the
 * word behind the record's +16 pointer at +928), logs
 * through ext_08309260 and returns the ext_08227120
 * result on the descriptor.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08227120(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0822a510(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;

    if (rec == 0)
        return ext_08309260(0x08338908u, 0x060909F3u, rec, arg3);
    uint32_t p = *(volatile uint32_t *)(uintptr_t)(rec + 16);
    *(uint32_t *)(_frame + 924) = 0x02000000u;
    *(uint16_t *)(_frame + 928) =
        (uint16_t)*(volatile uint32_t *)(uintptr_t)p;
    ext_08309260(0x08338908u, 0x060909ADu, 1, p);
    return ext_08227120(0xFFFFFFFFu,
                        (uint32_t)(uintptr_t)(_frame + 920) + 4u, 1, p);
}
