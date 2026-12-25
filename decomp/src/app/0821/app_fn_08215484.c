/*
 * app_fn_08215484 -- S865 stock function at 0x08215484.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 7/7 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08215484__08215484.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e63e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08218b38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08218b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08215484(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08215484;
L08215484:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r0;
    r4 = r1;
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821558a;
L08215492:
    r3 = 0x4B08u;
    r2 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000024u;
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000020u;
    r5 = 0x00000002u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x1838u;
    *(volatile uint16_t *)((_frame + 976)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r5;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r6 = *(volatile uint8_t *)((_frame + 976));
    r2 = *(volatile uint32_t *)((_frame + 980));
    r3 = *(volatile uint8_t *)((_frame + 977));
    r1 = 0x06078741u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 944)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r2;
    r0 = 0x08339484u;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x0000000Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 948)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 948)) + 4) = r1;
    *(volatile uint32_t *)((_frame + 956)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 956)) + 4) = r2;
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r2;
    r0 = 0x14233138u;
    r2 = r6;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08218b38(r0, r1, r2, r3);
    r3 = 0x14207334u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08215586;
L082154e8:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = 0x00000005u;
    r2 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000024u;
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000028u;
    r0 = 0x1837u;
    *(volatile uint8_t *)((_frame + 987)) = (uint8_t)r3;
    *(volatile uint8_t *)((_frame + 984)) = (uint8_t)r6;
    *(volatile uint8_t *)((_frame + 985)) = (uint8_t)r6;
    *(volatile uint8_t *)((_frame + 986)) = (uint8_t)r6;
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r6;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r9;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r3 = 0x00000040u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 952)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r3;
    r8 = *(volatile uint32_t *)((_frame + 985));
    r3 = *(volatile uint32_t *)((_frame + 980));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 984));
    r1 = 0x060787B9u;
    r0 = 0x08339484u;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r2 = r9;
    r3 = r8;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 984));
    r0 = 0x1423314Au;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r8;
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000000Cu;
    r1 = 0x00000018u;
    *(volatile uint32_t *)((_frame + 948)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 948)) + 4) = r1;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000040u;
    }
    if (fZ) {
        r3 = 0x00000060u;
    }
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r1 = r2;
    r3 = r6;
    r0 = ext_08218b84(r0, r1, r2, r3);
    r3 = r5;
L08215560:
    r2 = 0x14233138u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r2;
    r2 = 0x000F05DCu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) + 4) = r5;
    r0 = 0x08339484u;
    r1 = 0x06078839u;
    *(volatile uint32_t *)((_frame + 944)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r7;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r5;
L08215580:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L08215586:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08215560;
L0821558a:
    r0 = 0x03FFFFF1u;
    goto L08215580;
    return r0;
}
