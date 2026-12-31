/*
 * update_cached_byte_if_changed__0825ef5c -- S865 stock function at 0x0825ef5c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slot is dead, so no
 * frame is retained. The byte comparison is a full-word
 * compare against the entry a0, as the render computes
 * it; the store writes a0's low byte.
 *
 * OZ Phase 1-C fix (asm audit ASM-AUDIT-P1 record 8,
 * checklist item (a)): on the changed path stock does NOT
 * return here -- after the store at 0x0825ef78 the exit is
 * pop.w {r4, lr} at 0x0825ef7a plus a tail branch
 * b.w 0x0825c368 at 0x0825ef7e, entered with r0 = the
 * 0x08309260 result, r2 = the old cached byte and
 * r3 = the cached record pointer (r1 is dead: the target
 * overwrites it before any use, so 0 is passed). The
 * unchanged and null-pointer paths keep the plain return
 * of the first callee's result (pop {r4, pc} at
 * 0x0825ef82). Restored as a tail call below; the Rust
 * port mirrors it. Proof: RESULTS-OZ-P1C (relocated gate
 * + fn_diff + the directed capture leg
 * p1c/directed_0825ef5c.py, which the standard corpora
 * cannot convict -- they never observe the tail).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c368(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t update_cached_byte_if_changed__0825ef5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t res = ext_08309260(0x08339008u, 0x060BAB37u, 0x00000001u, a0);
    uint32_t p = *(volatile uint32_t *)(uintptr_t)0x1423B3A0u;
    if (p != 0) {
        uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 12);
        if (b != a0) {
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 12) = (uint8_t)a0;
            return ext_0825c368(res, 0u, b, p);
        }
    }
    return res;
}
