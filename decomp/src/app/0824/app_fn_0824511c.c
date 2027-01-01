/*
 * app_fn_0824511C -- S865 stock function at 0x0824511c.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 *
 * OZ P1-L4 fix (ASM-AUDIT-P1K3 §3): stock pushes
 * {r0, r1, r4, lr} and reads three caller stack-passed
 * bytes at [sp+0x10] / [sp+0x14] / [sp+0x18] -- the
 * AAPCS stack arguments in slots 5..7 at the entry sp.
 * The IJ2 twin read them from a function-local static
 * frame at offsets 1024/1028/1032 (permanently zero), so
 * the packed bytes always carried zero stack fields.
 * Restored at the in-tree path with the honest form
 * (the P1-C 0x081f7560 pattern): the three stack words
 * are real parameters in slots 5..7 and the packed
 * bytes are taken from their low bytes, exactly as
 * stock's ldrb loads do. The packed-byte slots stay in
 * the frame and are passed by pointer, as before.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08247060(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0824511c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3,
                     uint32_t st0, uint32_t st1, uint32_t st2)
{
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    uint32_t s4 = (uint8_t)st0;
    if (s4 >= 3u) s4 = 3u;
    uint32_t packed = ((a3 << 4) & 0x10u) | (s4 & 3u)
        | ((a2 << 5) & 0x20u) | ((a1 << 6) & 0x40u) | (a0 << 7);
    *(volatile uint8_t *)(_frame + 1008) = (uint8_t)packed;
    uint32_t s5 = (uint8_t)st1;
    if (s5 >= 0x1Fu) s5 = 0x1Fu;
    uint32_t s6 = (uint8_t)st2;
    if (s6 >= 7u) s6 = 7u;
    uint32_t packed2 = (s6 & 7u) | (s5 << 3);
    *(volatile uint8_t *)(_frame + 1012) = (uint8_t)packed2;
    ext_08247060(0x53u, (uint32_t)(uintptr_t)(_frame + 1008), 1u, packed2);
    /* P1-H form: bind the final call's result and take a
     * volatile post-call frame reload, so the frame stays
     * live across the call and it cannot become a sibling
     * call (stock's final exit is BL + pop {r4, pc}). */
    uint32_t res = ext_08247060(0x54u, (uint32_t)(uintptr_t)(_frame + 1008) + 4u,
                                1u, packed2);
    (void)*(volatile uint32_t *)(_frame + 1008);
    return res;
}
