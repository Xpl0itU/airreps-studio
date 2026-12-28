/*
 * app_fn_081DD9D4 -- S865 stock function at 0x081dd9d4.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The frame is retained: a record is
 * built at _frame + 1004 by ext_082665c0 and
 * ext_081de404, two of its bytes are mirrored as words at
 * +992/+996, four more bytes feed ext_081def44, whose
 * result (plus the entry a0) addresses ext_081defbc;
 * ext_081de330 and a closing ext_081de2f4 finish the
 * exchange. The function returns 0. The entry a1 is
 * overwritten before it is read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de2f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081de330(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081de404(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081def44(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081defbc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081dd9d4(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    ext_081de2f4(0, 1, arg2, arg3);
    ext_082665c0((uint32_t)(uintptr_t)(_frame + 1004), 0, 0xAu, arg3);
    ext_081de404((uint32_t)(uintptr_t)(_frame + 1004), 0, 0xAu, arg3);
    *(volatile uint32_t *)(_frame + 996) = *(volatile uint8_t *)(_frame + 1004);
    *(volatile uint32_t *)(_frame + 992) = *(volatile uint8_t *)(_frame + 1005);
    uint32_t r = ext_081def44(*(volatile uint8_t *)(_frame + 1010),
                              *(volatile uint8_t *)(_frame + 1008),
                              *(volatile uint8_t *)(_frame + 1007),
                              *(volatile uint8_t *)(_frame + 1006));
    ext_081defbc(r + arg0, (uint32_t)(uintptr_t)(_frame + 1004),
                 *(volatile uint8_t *)(_frame + 1007),
                 *(volatile uint8_t *)(_frame + 1006));
    ext_081de330((uint32_t)(uintptr_t)(_frame + 1004), 0, 0x10u,
                 *(volatile uint8_t *)(_frame + 1006));
    ext_081de2f4(0, 0, 0x10u, *(volatile uint8_t *)(_frame + 1006));
    return 0;
}
