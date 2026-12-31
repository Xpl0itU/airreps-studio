/*
 * app_fn_081E6128 -- S865 stock function at 0x081e6128.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 *
 * Task OI (2026-12-31): the fall-through exit is a tail
 * branch, not a return: after the log call stock loads
 * r1 = 0x0601B3D0, sets r2 = 0x204 and r0 = r1 + 0x36 and
 * tail-branches (pop {r3, lr}; b.w) to the handler-family
 * callee 0x08267e20, with r3 still holding the fixed cell
 * 0x1423035C (the log call's r3, preserved by the call).
 * The render returned the constant instead; restored
 * here (NX-OA §3).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308f00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309630(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e6128(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_08309630(a0, a1, a2, a3);
    if (v != 2u) return v;
    uint32_t w = *(volatile uint32_t *)(uintptr_t)0x1423035Cu;
    uint32_t t = ext_08308f00(w, a1, a2, 0x1423035Cu);
    if (t != 0) return t;
    ext_08309e10(0x0833936Cu, 0x0601B39Au, 0u, 0x1423035Cu);
    return ext_08267e20(0x0601B3D0u + 0x36u, 0x0601B3D0u, 0x204u,
                        0x1423035Cu);
}
