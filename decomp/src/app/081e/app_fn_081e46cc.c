/*
 * app_fn_081e46cc -- S865 stock function at 0x081E46CC.
 *
 * C conversion (Task GU, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task GU run, 2026-12-25): this
 * record entered Task GU in the coverage-partial successor
 * pool (a diagnosed stay of an earlier tranche).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (3 pointer-arg accesses, 0 arg fields, 3 global fields); 46 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 16/16 (full).
 * Joint steering drew 9 case(s) under the extended search (depth 12, budget 48).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081e46cc__081e46cc.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e4590(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e45a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e45d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e45e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309270(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309840(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e46cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e46cc;
L081e46cc:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r2;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e473e;
L081e46d4:
    { int64_t _d = (int64_t)(r1) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000004u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r5 = 0x0428F270u;
    { int64_t _d = (int64_t)(r1) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000000Au)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081e4700;
L081e46dc:
    switch (r1) {
    case 0: goto L081e46fc;
    case 1: goto L081e4704;
    case 2: goto L081e470a;
    case 3: goto L081e4700;
    case 4: goto L081e4700;
    case 5: goto L081e471a;
    case 6: goto L081e472c;
    case 7: goto L081e4700;
    case 8: goto L081e4700;
    case 9: goto L081e4736;
    case 10: goto L081e46ec;
    default: return r0; }
L081e46ec:
    r3 = 0x14230328u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = 0x00000000u;
    }
    if (!fZ) {
        r0 = 0x00000015u;
    }
L081e46f8:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081e46fc:
    r0 = ext_081e4590(r0, r1, r2, r3);
L081e4700:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081e46f8;
L081e4704:
    r0 = ext_081e45a4(r0, r1, r2, r3);
    goto L081e4700;
L081e470a:
    r0 = ext_081e45d8(r0, r1, r2, r3);
    if (r0 == 0) goto L081e4716;
L081e4710:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    goto L081e4700;
L081e4716:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r0;
    goto L081e46f8;
L081e471a:
    r0 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r0 = ext_08309840(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
L081e4722:
    r0 = *(volatile uint32_t *)((_frame + 1004));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r0 = ext_08309270(r0, r1, r2, r3);
    goto L081e4700;
L081e472c:
    r0 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r0 = ext_08309840(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    goto L081e4722;
L081e4736:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e45e8(r0, r1, r2, r3);
    goto L081e4700;
L081e473e:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081e46f8;
    return r0;
}
