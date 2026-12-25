/*
 * app_fn_081e44c0 -- S865 stock function at 0x081E44C0.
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
 * instruction stream (1 pointer-arg accesses, 0 arg fields, 7 global fields); 34 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 14/14 (full).
 * Joint steering drew 6 case(s) under the extended search (depth 12, budget 48).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081e44c0__081e44c0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e30d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e316c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e44b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309270(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309840(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a200(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e44c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e44c0;
L081e44c0:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r2;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e4562;
L081e44ca:
    { int64_t _d = (int64_t)(r1) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000004u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r4 = 0x0428F220u;
    { int64_t _d = (int64_t)(r1) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000009u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081e44e6;
L081e44d2:
    switch (r1) {
    case 0: goto L081e44e0;
    case 1: goto L081e44ea;
    case 2: goto L081e44e6;
    case 3: goto L081e44e6;
    case 4: goto L081e44e6;
    case 5: goto L081e44f0;
    case 6: goto L081e4502;
    case 7: goto L081e44e6;
    case 8: goto L081e44e6;
    case 9: goto L081e450c;
    default: return r0; }
L081e44e0:
    r3 = 0x0428F26Cu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
L081e44e6:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081e4564;
L081e44ea:
    r3 = 0x0428F26Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    goto L081e44e6;
L081e44f0:
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r0 = ext_08309840(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
L081e44f8:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r0 = *(volatile uint32_t *)((_frame + 984));
L081e44fc:
    r0 = ext_08309270(r0, r1, r2, r3);
    goto L081e44e6;
L081e4502:
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r0 = ext_08309840(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    goto L081e44f8;
L081e450c:
    r0 = ext_081e44b8(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e44e6;
L081e4516:
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Cu;
    r0 = ext_08309840(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r5;
    r0 = ext_081e30d4(r0, r1, r2, r3);
    r5 = r0;
    r0 = *(volatile uint32_t *)((_frame + 980));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r0 = ext_08309270(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000200u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000200u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r5 = 0x00000200u;
    }
    r3 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r0 = r6;
    *(volatile uint32_t *)((_frame + 984)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r5;
    r0 = ext_0830a200(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Cu;
    r0 = ext_08309840(r0, r1, r2, r3);
    r0 = 0x0428F220u;
    r1 = r5;
    r0 = ext_081e316c(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 980));
    goto L081e44fc;
L081e4562:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081e4564:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
