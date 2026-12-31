/*
 * app_fn_081D7460 -- S865 stock function at 0x081D7460.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame stores and flag
 * bookkeeping dropped as scaffolding; the render is a
 * straight-line sequence of four calls with constant
 * arguments, transcribed in order.
 *
 * OZ Phase 1-C fix (asm audit ASM-AUDIT-P1 record 9,
 * checklist item (a)): stock has NO return in the span --
 * its sole exit is pop.w {r3, lr} at 0x081d748e plus a
 * tail branch b.w 0x081d9c3c at 0x081d7492, entered with
 * r0 = the 0x081d9bac result. The tail block stores 0 to
 * [r0+8] and [r0+0x18] and continues at 0x081d9c20, which
 * zeroes [r0+4], [r0+0xc..0x23] fields and tail-branches
 * to 0x081d9428 with (1, 0, pool, 0); that call's result
 * is the function's result. r1..r3 at the tail entry are
 * dead (the block and its continuation set every register
 * they read), so 0 is passed for them. Restored as a tail
 * call below; the Rust port mirrors it. Proof:
 * RESULTS-OZ-P1C (relocated gate + fn_diff; pre-fix the
 * gate scored 0 comparable / 35 failures).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9428(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d9bac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d9c3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e0c2c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d7460(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    ext_081d9428(0x2503u, 0u, 0u, 1u);
    ext_081d9428(0x0501u, 0u, 0u, 1u);
    ext_081e0c2c(0x16u, 0u, 0u, 1u);
    return ext_081d9c3c(ext_081d9bac(5u, 0u, 0u, 1u), 0u, 0u, 0u);
}
