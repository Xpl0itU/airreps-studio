/*
 * app_fn_08270510 -- S865 stock function at 0x08270510.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the descriptor at _frame + 984 is passed to both calls.
 * It builds the descriptor (0x082705BD at +996, the entry
 * value at +1012, 0x0832C28A at +1004, a1 at +1008, 0xA
 * at +1000) and submits it through ext_08283798 then
 * ext_08284044, returning the second result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08284044(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08270510(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 996) = 0x082705BDu;
    *(uint32_t *)(_frame + 1012) = arg0;
    *(uint32_t *)(_frame + 1004) = 0x0832C28Au;
    *(uint32_t *)(_frame + 1008) = arg1;
    *(uint16_t *)(_frame + 1000) = 0xAu;
    ext_08283798((uint32_t)(uintptr_t)(_frame + 984) + 4u, arg2, 6, arg2);
    return ext_08284044((uint32_t)(uintptr_t)(_frame + 984) + 4u,
                        arg2, 6, arg2);
}
