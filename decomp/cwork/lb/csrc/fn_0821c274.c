/*
 * app_fn_0821C274 -- S865 stock function at 0x0821c274.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping and
 * the IT-block scaffolding transcribed to the plain
 * conditional they evaluate to; behaviour transcribed
 * block by block. The frame is retained: frame + 1004 is
 * passed to the first two callees (the entry a0 is stored
 * there over the entry a1). The last callee's second and
 * third arguments are path-dependent and are tracked in
 * v1/v2.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fda92(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821c1e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0821c274(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1000) = a0;
    *(uint32_t *)(_frame + 1004) = a1;
    *(uint32_t *)(_frame + 1008) = a2;
    *(volatile uint32_t *)(_frame + 1004) = a0;
    uint32_t argp = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    uint32_t v = ext_082186b8(0x0000000Au, argp, a2, a3);
    uint32_t u = ext_082186b0(v, argp, a2, a3);
    uint32_t nxt = *(volatile uint32_t *)((uint8_t *)(uintptr_t)u + 4);
    if (v != 0)
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)v + 16) =
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)v + 16) | 0x00000004u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)u + 24) = (uint16_t)
        ((*(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 10) >> 4)
         & 0x00000FFFu);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)u + 20) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 12);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)u + 32) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 16);
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 10);
    uint32_t sh = b << 0x0000001Cu;
    uint32_t field = (sh != 0) ? (b & 0x0000000Fu) : 0xFFFFFFFFu;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)u + 16) = field;
    if (nxt == 0)
        return u;
    uint32_t w = ext_081fda92(nxt + 4u, sh, nxt, field);
    uint32_t v1 = sh;
    uint32_t v2 = nxt;
    if (w == 0) {
        ext_08267e20(0x0607F193u + 0x0000004Eu, 0x0607F193u, 0x000003EDu,
                     field);
        v1 = 0x0607F193u;
        v2 = 0x000003EDu;
    }
    return ext_0821c1e0(w, v1, v2, field);
}
