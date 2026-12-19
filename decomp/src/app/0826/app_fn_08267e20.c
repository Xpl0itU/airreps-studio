/*
 * app_fn_08267e20 -- S865 stock function at 0x08267e20.
 *
 * C conversion (Task FJ, 2026-12-19) -- promoted to C-semantic
 * under the no-assembly rule, under the MIXED
 * FAULT-EQUIVALENCE GATE stated below.
 * Proof (verify_ej.py, full chain, fresh Task FJ run,
 * 2026-12-19): standard seeded corpus under the mixed
 * fault-equivalence check PASS (128 cases: 128 faulted
 * at the declared access with identical compared
 * memory, 0 completing in this corpus); generic
 * directed corpora 75+34 compared, zero failures (the
 * corpora's callee-model variants exercise the
 * completing path); bespoke formed corpus 2 cases (1
 * compared — the completing path; 1 coverage witness,
 * skipped as a comparison by design); block coverage
 * 4/4 (full).
 * Twin of 0x08267dd4: a fatal-error handler. If the
 * gate callee ext_081e4f7a returns 0, it pops and
 * tail-branches out (the completing path). Otherwise
 * it masks interrupts, posts a fatal record (code 2,
 * the three argument words, and a fourth word from
 * the literal pool) to the record buffer at
 * 0x14240558, sets the SCB flag word's bit 3, then
 * stores 1 to 0xFFFFFFF1 and spins (b .) — the
 * non-returning fatal path.
 * MIXED FAULT-EQUIVALENCE GATE (verbatim): this record
 * is promoted iff, over the standard seeded corpus run
 * with the declared fault page refused (never
 * demand-mapped, so the fault is deterministic):
 * (1) every case's class — completing or faulting —
 * is the same on both sides; (2) completing cases are
 * identical under the standard state compare (r0,
 * r4-r11, SP, non-stack memory); (3) faulting cases
 * fault at the declared access — a write to
 * 0xFFFFFFF1 — on both sides, with identical compared
 * memory at the fault (scratch, RAM windows, written
 * demand pages; stack excluded); (4) at least one
 * case compares at the declared fault. Machine
 * registers and SP are not compared at the fault: a
 * compiled candidate's registers mid-function hold
 * compiler temporaries, not the function's logical
 * registers. The spin block (0x08267e64) is covered by
 * the bespoke witness case, which pre-maps the fault
 * page by a poke so the store lands and both sides
 * reach the spin (the case itself is skipped as a
 * comparison). The record was one of the two by-design
 * non-returning fatal-path stays of the FE closing
 * enumeration; the gate above is the adjudication
 * those stays were waiting for.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e4f7a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e55f2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_08267e20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r7 = 0;
    uint32_t r8 = 0;
    uint32_t r9 = 0;
    uint32_t r10 = 0;
    uint32_t r11 = 0;
    uint32_t r12 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08267e20;
L08267e20:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r5 = r1;
    r4 = r2;
    r0 = ext_081e4f7a(r0, r1, r2, r3);
    if (r0 != 0) goto L08267e38;
L08267e2e:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r0 = 0x0832A1DEu;
    return r0;
L08267e38:
    r3 = 0; /* mrs primask: modelled 0 */
    /* cpsid (no observable effect in model) */
    r0 = ext_081e55f2(r0, r1, r2, r3);
    r2 = 0xE000ED00u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20));
    r3 = (r3 | 0x00000008u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20)) = (uint32_t)r3;
    r3 = 0x14240558u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3)) + 4) = r6;
    r2 = 0x060C29F6u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = r5;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) + 4) = r4;
    r3 = ~0x0000000Eu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
L08267e64:
    goto L08267e64;
    return r0;
}
