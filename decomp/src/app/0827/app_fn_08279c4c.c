/*
 * app_fn_08279c4c -- S865 stock function at 0x08279c4c.
 *
 * C conversion (Task FI2, 2026-12-19) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (verify_ej.py, full chain, fresh Task FI2 run,
 * 2026-12-19): standard seeded differential PASS (128 cases,
 * under the environment call model declared for this
 * record, see below); generic directed corpora 111+64
 * compared, zero failures; block coverage 4/4 (full).
 * The record's std INCONCLUSIVE was a corpus-applicability
 * artefact: its only loop (at 0x08279c5e) exits iff
 * ext_08282d38 returns 0, and under the pure callee
 * abstraction the return register keeps its entry value
 * (a halfword ORred with 0x14000000 — never 0), so the
 * original completed on no seeded std input (Task FH:
 * 0/128 comparable). The declared environment model
 * (vdz.ENV_MODEL, the Task DZ mechanism) has the callee
 * answer nonzero once — the loop body executes — then 0,
 * identically for original and candidate. Generic
 * coverage grew under the same model (74+32 -> 111+64
 * compared) with zero failures.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08287b80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_08279c4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08279c4c;
L08279c4c:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r0 = ext_08287b80(r0, r1, r2, r3);
    r8 = 0x082798B5u;
    r7 = 0x0603D0FBu;
    r6 = 0x0830F7B7u;
L08279c5e:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = r8;
    r0 = (r0 | 0x14000000u);
    r0 = ext_08282d38(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08279c82;
L08279c6e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r1 = r7;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = ext_08282b50(r0, r1, r2, r3);
    goto L08279c5e;
L08279c82:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
