/*
 * app_fn_0820C6C8 -- S865 stock function at 0x0820c6c8.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record at frame + 968
 * holds the fourth argument, its fields are read back to
 * build the byte record at frame + 976, and both frame
 * addresses are passed to callees. The return value is 8
 * on the full path and 0 on every early exit.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082650c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0820c6c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint32_t *)(_frame + 968) = a3;
    ext_08309260(0x08338940u, 0x06070F16u, 0x00000002u, a0);
    if (a1 == 0 || a0 != 0)
        return 0;
    uint32_t v = ext_082650c8(0x00000006u,
                              (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u,
                              0x00000002u, a0);
    if (v != 0)
        return 0;
    if (a3 == 0)
        return 8;
    *(volatile uint32_t *)(_frame + 976) = *(volatile uint32_t *)(_frame + 984);
    *(volatile uint8_t *)(_frame + 980) =
        (uint8_t)*(volatile uint32_t *)(_frame + 988);
    uint32_t w = *(volatile uint32_t *)(_frame + 992);
    *(volatile uint8_t *)(_frame + 981) = (uint8_t)w;
    *(volatile uint8_t *)(_frame + 982) = (uint8_t)(w >> 8);
    *(volatile uint8_t *)(_frame + 983) = (uint8_t)(w >> 0x10u);
    ext_08309de0(a2, (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u,
                 0x00000008u, w >> 0x10u);
    ext_08309260(0x08338940u, 0x06070F62u, 0x00000001u, a2);
    return 8;
}
