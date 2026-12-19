/*
 * app_fn_08342928 -- S865 stock function at 0x08342928.
 *
 * C conversion (Task FJ, 2026-12-19) -- promoted to C-semantic
 * under the no-assembly rule, under the FAULT-EQUIVALENCE
 * GATE stated below (not the completion gate).
 * Proof (verify_ej.py, full chain, fresh Task FJ run,
 * 2026-12-19): standard seeded corpus under the
 * fault-equivalence check PASS (128 cases, 0 skipped);
 * generic directed corpora inapplicable (0 + 0 compared,
 * zero failures — no case completes on either side, by
 * design); block coverage 2/2 (full).
 * The 12-byte body is a deliberate fault stub: strd
 * r5, r4, [r3, #8]; mvn r3, #0xe; str r2, [r3] (a store
 * to 0xFFFFFFF1); b . (spin). It never returns.
 * FAULT-EQUIVALENCE GATE (verbatim): this record is
 * promoted iff, over the standard seeded corpus run
 * with the declared fault page refused (never
 * demand-mapped, so the fault is deterministic): (1)
 * the original faults at the declared access — a write
 * to 0xFFFFFFF1 — on every comparable case; (2) the
 * candidate faults at the same address with the same
 * access class; (3) neither side completes any case;
 * (4) the compared memory at the fault (scratch, the
 * RAM windows and written demand pages; stack
 * excluded) is identical on every comparable case.
 * Machine registers and SP are not compared at the
 * fault: a compiled candidate's registers mid-function
 * hold compiler temporaries (its zeroing-loop counter,
 * its frame pointer), not the function's logical
 * registers, and its SP is its own prologue's. Under
 * the plain harness hook the fault page IS
 * demand-mapped, the store lands, and the trailing
 * spin burns the instruction cap — the shape that made
 * the plain chain report INCONCLUSIVE (Task FI2); the
 * refusal is what makes the fault observable.
 * The candidate is generated under the entry-register
 * model (gen_band.ENTRY_REGS): the opening strd stores
 * the entry r4/r5 pair as data, and without the
 * declaration the candidate stores its zero-initialised
 * locals instead — the fault check FAILS on exactly
 * that difference (Task FJ negative control, case 0,
 * low RAM window), so the declaration is load-bearing,
 * not decorative.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t app_fn_08342928(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4 = *(volatile uint32_t *)(uintptr_t)0x50000000u;
    uint32_t r5 = *(volatile uint32_t *)(uintptr_t)0x50000004u;
    uint32_t r6 = *(volatile uint32_t *)(uintptr_t)0x50000008u;
    uint32_t r7 = *(volatile uint32_t *)(uintptr_t)0x5000000cu;
    uint32_t r8 = *(volatile uint32_t *)(uintptr_t)0x50000010u;
    uint32_t r9 = *(volatile uint32_t *)(uintptr_t)0x50000014u;
    uint32_t r10 = *(volatile uint32_t *)(uintptr_t)0x50000018u;
    uint32_t r11 = *(volatile uint32_t *)(uintptr_t)0x5000001cu;
    uint32_t r12 = *(volatile uint32_t *)(uintptr_t)0x50000020u;
    uint32_t lr_ = *(volatile uint32_t *)(uintptr_t)0x50000024u, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08342928;
L08342928:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = r5;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) + 4) = r4;
    r3 = ~0x0000000Eu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
L08342932:
    goto L08342932;
    return r0;
}
