/*
 * app_fn_082434B8 -- S865 stock function at 0x082434b8.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record at frame + 1000
 * is passed by address (frame + 1004) to both callees and
 * its byte is read-modify-written between the calls,
 * exactly as the render does. The return value is the
 * second callee's result, or the first's when nonzero.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08242f58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08242f66(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082434b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint32_t *)(_frame + 1000) = a0;
    *(volatile uint32_t *)(_frame + 1004) = a1;
    *(volatile uint32_t *)(_frame + 1008) = a2;
    uint32_t rec = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    uint32_t u = ext_08242f58(a0, 0x0000000Au, rec, 0x00000001u);
    if (u != 0)
        return u;
    uint32_t b = *(volatile uint8_t *)(_frame + 1004);
    b = (b & ~0x00000007u) | ((a1 << 0) & 0x00000007u);
    *(volatile uint8_t *)(_frame + 1004) = (uint8_t)b;
    return ext_08242f66(a0, 0x0000000Au, rec, 0x00000001u);
}
