/*
 * app_fn_08339684 -- S865 stock function at 0x08339684.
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
 * instruction stream (1 pointer-arg accesses, 1 arg fields, 0 global fields); 45 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 33/33 (full).
 * Joint steering drew 15 case(s) under the extended search (depth 12, budget 48).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08339684__08339684.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08339684(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08339684;
L08339684:
    { int64_t _d = (int64_t)(r0) - (0x00000015u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000015u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0833977a;
L08339688:
    switch (r0) {
    case 0: goto L083396a2;
    case 1: goto L083396ae;
    case 2: goto L083396ba;
    case 3: goto L083396c6;
    case 4: goto L083396d2;
    case 5: goto L083396da;
    case 6: goto L083396e6;
    case 7: goto L083396ee;
    case 8: goto L083396f6;
    case 9: goto L083396fe;
    case 10: goto L08339706;
    case 11: goto L08339712;
    case 12: goto L0833971a;
    case 13: goto L08339726;
    case 14: goto L08339732;
    case 15: goto L0833973a;
    case 16: goto L08339746;
    case 17: goto L0833974e;
    case 18: goto L08339756;
    case 19: goto L0833975e;
    case 20: goto L08339766;
    case 21: goto L0833976e;
    default: return r0; }
L083396a2:
    r3 = 0xA2020000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 560));
L083396a8:
    r0 = (r0 & 0x00000007u);
    return r0;
L083396ae:
    r3 = 0xA2020000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 560));
L083396b4:
    r0 = (r0 >> 8) & 0x00000007u;
    return r0;
L083396ba:
    r3 = 0xA2020000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 560));
L083396c0:
    r0 = (r0 >> 16) & 0x00000007u;
    return r0;
L083396c6:
    r3 = 0xA2020000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 560));
L083396cc:
    r0 = (r0 >> 24) & 0x00000007u;
    return r0;
L083396d2:
    r3 = 0xA2020000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 564));
    goto L083396a8;
L083396da:
    r3 = 0xA2020000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 564));
L083396e0:
    r0 = (r0 >> 8) & 0x00000003u;
    return r0;
L083396e6:
    r3 = 0xA2020000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 568));
    goto L083396a8;
L083396ee:
    r3 = 0xA2020000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 568));
    goto L083396b4;
L083396f6:
    r3 = 0xA2020000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 568));
    goto L083396c0;
L083396fe:
    r3 = 0xA2020000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 568));
    goto L083396cc;
L08339706:
    r3 = 0xA2020000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 576));
L0833970c:
    r0 = (r0 & 0x00000001u);
    return r0;
L08339712:
    r3 = 0xA2020000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 572));
    goto L083396e0;
L0833971a:
    r3 = 0xA2020000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 572));
L08339720:
    r0 = (r0 >> 16) & 0x00000003u;
    return r0;
L08339726:
    r3 = 0xA2020000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 576));
    r0 = (r0 >> 8) & 0x00000001u;
    return r0;
L08339732:
    r3 = 0xA2220000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516));
    goto L0833970c;
L0833973a:
    r3 = 0xA2220000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 512));
L08339740:
    r0 = (r0 & 0x00000003u);
    return r0;
L08339746:
    r3 = 0xA2220000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 512));
    goto L083396e0;
L0833974e:
    r3 = 0xA2220000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 512));
    goto L08339720;
L08339756:
    r3 = 0xA2020000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 772));
    goto L08339740;
L0833975e:
    r3 = 0xA2020000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 772));
    goto L083396e0;
L08339766:
    r3 = 0xA2020000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 772));
    goto L08339720;
L0833976e:
    r3 = 0xA2020000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 772));
    r0 = (r0 >> 24) & 0x00000003u;
    return r0;
L0833977a:
    r3 = r0 - 0x00000016u;
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r3 = 0x142094A1u;
    }
    if ((!fC || fZ)) {
        r0 = r0 + r3;
    }
    if ((!fC || fZ)) {
        r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -22));
    }
    if ((fC && !fZ)) {
        r0 = 0x00000000u;
    }
    return r0;
    return r0;
}
