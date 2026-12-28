/*
 * app_fn_08271984 -- S865 stock function at 0x08271984.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The frame is retained: an argument
 * struct is assembled at _frame + 1000 (record pointer
 * +1, first record byte, then the 0x204E tag, the byte 8
 * and the record pointer at the unaligned +1011) and its
 * tail at +1008 is passed to ext_0826bfb0. After a
 * classification call to ext_081fc2e4, a clear flag byte
 * at 0x14241674 short-circuits to 0x03FFFFF5; otherwise
 * ext_082832d0 runs, the struct is submitted, and
 * ext_082832ec closes the exchange. Entry a1/a2/a3 are
 * overwritten before they are read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08271984(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2; (void)arg3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint32_t *)(_frame + 1000) = rec + 1;
    *(volatile uint32_t *)(_frame + 1004) =
        *(volatile uint8_t *)(uintptr_t)rec;
    uint32_t res = ext_081fc2e4(0x0830F803u, 0x06044F54u, 3,
                                *(volatile uint8_t *)(uintptr_t)(rec + 7));
    uint32_t flag = *(volatile uint8_t *)(uintptr_t)(0x14241518u + 348);
    if (flag == 0)
        return 0x03FFFFF5u;
    ext_082832d0(res, 0x06044F54u, 3, flag);
    *(volatile uint16_t *)(_frame + 1008) = 0x204Eu;
    *(volatile uint32_t *)(_frame + 1011) = rec;
    *(volatile uint8_t *)(_frame + 1010) = 8;
    uint32_t out = ext_0826bfb0((uint32_t)(uintptr_t)(_frame + 1000) + 8,
                                0, 0x0827220Du, 8);
    ext_082832ec(out, 0, 0x0827220Du, 8);
    return out;
}
