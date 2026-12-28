/*
 * app_fn_081D075A -- S865 stock function at 0x081d075a.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The frame is retained: a 20-byte record
 * is built at _frame + 980 by ext_082665c0, then three
 * fields are patched in -- the entry a2 at +992, a3 at
 * +996 and the low byte of a1 at +980 -- and the record
 * is submitted through ext_08309380, whose result is
 * returned. The remaining frame slots are dead register
 * spills.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309380(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d075a(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    ext_082665c0((uint32_t)(uintptr_t)(_frame + 980), 0, 0x14u, arg3);
    *(volatile uint32_t *)(_frame + 992) = arg2;
    *(volatile uint32_t *)(_frame + 996) = arg3;
    *(volatile uint8_t *)(_frame + 980) = (uint8_t)arg1;
    return ext_08309380(arg0, (uint32_t)(uintptr_t)(_frame + 980), 0x14u, arg3);
}
