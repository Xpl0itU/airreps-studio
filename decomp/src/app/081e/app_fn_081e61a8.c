/*
 * app_fn_081E61A8 -- S865 stock function at 0x081e61a8.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The success tail returns the
 * render's computed constant 0x0601B4BE + 0x36.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083090b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309630(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e61a8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t = ext_08309630(a0, a1, a2, a3);
    if (t != 2)
        return t;
    uint32_t w = *(volatile uint32_t *)(uintptr_t)0x14230360u;
    uint32_t u = ext_083090b0(w, 0xFFFFFFFFu, a2, 0x14230360u);
    if (u != 0)
        return u;
    ext_08309e10(0x0833936Cu, 0x0601B480u, u, 0x14230360u);
    /* OC Phase 1 (NX R1 F10): stock tail-branches to the
     * error handler 0x08267e20 with (0x0601B4BE + 0x36,
     * 0x0601B4BE, 0x21A, 0x14230360); restore it. */
    return ext_08267e20(0x0601B4BEu + 0x36u, 0x0601B4BEu, 0x21Au,
                        0x14230360u);
}
