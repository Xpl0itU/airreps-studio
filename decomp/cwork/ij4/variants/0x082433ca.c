/*
 * app_fn_082433CA -- S865 stock function at 0x082433ca.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record at frame + 1000
 * holds the two argument words, its bytes are edited in
 * place between the callee rounds, and its addresses are
 * passed to every callee. Each nonzero callee result is
 * returned immediately, as the render leaves it.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08242f58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08242f66(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08243082(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082433ca(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1000) = a0;
    *(uint32_t *)(_frame + 1004) = a1;
    *(uint32_t *)(_frame + 1008) = a2;
    uint32_t f0 = (uint32_t)(uintptr_t)(_frame + 1000);
    uint32_t f4 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    uint32_t v = ext_08242f58(a0, 0x00000056u, f0, 0x00000001u);
    if (v != 0)
        return v;
    *(volatile uint8_t *)(_frame + 1000) = (uint8_t)
        ((*(volatile uint8_t *)(_frame + 1000) & ~0x00000001u)
         | (a1 & 0x00000001u));
    v = ext_08242f66(a0, 0x00000056u, f0, 0x00000001u);
    if (v != 0)
        return v;
    v = ext_08243082(a0, 0x00000001u, f0, 0x00000001u);
    if (v != 0)
        return v;
    v = ext_08242f58(a0, 0x00000017u, f4, 0x00000001u);
    if (v != 0)
        return v;
    *(volatile uint8_t *)(_frame + 1004) = (uint8_t)
        ((*(volatile uint8_t *)(_frame + 1004) & ~0x00000080u)
         | (((a1 >> 1) << 7) & 0x00000080u));
    v = ext_08242f66(a0, 0x00000017u, f4, 0x00000001u);
    if (v != 0)
        return v;
    return ext_08243082(a0, v, f4, 0x00000001u);
}
