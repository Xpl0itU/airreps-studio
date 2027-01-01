/*
 * app_fn_082075E8 -- S865 stock function at 0x082075E8.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The local buffer below
 * reproduces the render's frame bytes exactly: six zeroed
 * bytes plus the high half of a1, which the render's entry
 * frame store leaves in the top two bytes. The gated
 * middle calls run only when
 * the table byte and a1 are both nonzero, and every path
 * ends in the final call. Proof is the fw-opt adjudication
 * of this source (see RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08206ed8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820756c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082204f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082075e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t idx = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 25);
    uint32_t ent = *(volatile uint8_t *)(uintptr_t)(0x14232708u
                                                    + (idx << 5) + 20u);
    if (ent != 0 && a1 != 0) {
        uint32_t buf[2];
        uint32_t bufaddr = (uint32_t)(uintptr_t)buf;
        *(uint32_t *)((uint8_t *)buf) = 0;
        *(uint16_t *)((uint8_t *)buf + 4) = 0;
        *(uint16_t *)((uint8_t *)buf + 6) = (uint16_t)(a1 >> 16);
        uint32_t w = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0);
        ext_0820756c(bufaddr, w, idx, ent);
        uint32_t v72 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 72);
        if (ext_082204f0(bufaddr, v72, idx, ent) != 0)
            ext_08309260(0x08338CC0u, 0x06068C22u, 0u, ent);
    }
    /* OZ P1-L5B fix (ASM-AUDIT-P1K4 §4.4): stock makes
     * the final call by BL + return; the bare return let
     * GCC sibling-call it (the Rust blob already exits
     * BL + return and is untouched). Bind the result and
     * take a volatile post-call frame reload (P1-H form)
     * so the frame stays live across the call. */
    uint32_t _frame[4];
    _frame[0] = ent;
    uint32_t res = ext_08206ed8(a0, a1, a2, ent);
    (void)*(volatile uint32_t *)(_frame + 0);
    return res;
}
