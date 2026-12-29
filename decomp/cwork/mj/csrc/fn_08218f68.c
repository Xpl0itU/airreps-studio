/*
 * app_fn_08218F68 -- S865 stock function at 0x08218f68.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the buffer at frame + 848
 * is initialised by the first callee and passed to the
 * two later ones. The size argument of the lookup callee
 * is whatever the register holds at that point (0x3DA
 * when the oversize log ran, else 0xA0), as the render
 * leaves it.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e48e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f760(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08218f68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    ext_0820e48e((uint32_t)(uintptr_t)(_frame + 848), 0u, 0x000000A0u, a3);
    uint32_t arg2 = 0x000000A0u;
    if (a2 > 0x00000020u) {
        ext_08267e20(0x0607C2E2u + 0x00000047u, 0x0607C2E2u, 0x000003DAu, a3);
        arg2 = 0x000003DAu;
    }
    if (a0 == 0 || a1 == 0)
        return 0;
    uint32_t v = ext_0821f760(a0, (uint32_t)(uintptr_t)(_frame + 848),
                              arg2, a3);
    if (v != 0)
        return 0;
    ext_0820e4aa(a1, (uint32_t)(uintptr_t)(_frame + 848) + 0x00000020u,
                 a2, a3);
    return 1;
}
