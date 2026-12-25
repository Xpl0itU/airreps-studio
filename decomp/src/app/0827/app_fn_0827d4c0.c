/*
 * app_fn_0827d4c0 -- S865 stock function at 0x0827D4C0.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GJ run, 2026-12-23): the seeded flat-fill corpora
 * produced no comparable case for this record (the
 * original faults / never returns on flat inputs), or
 * left its coverage partial. Formed-input generation
 * (tools/ft_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (18 pointer-arg accesses, 3 arg fields, 0 global fields); 94 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 17/17 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0827d4c0__0827d4c0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827c2b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281af0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281b34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281b4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0827d4c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827d4c0;
L0827d4c0:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r3;
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 56));
    if (r0 == 0) goto L0827d50c;
L0827d4ca:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -2));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000001u;
    }
    { int64_t _d = (int64_t)(r0) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000004u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r0 = ext_08281b4c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r0;
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    r1 = 0x00000036u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = ext_0827c2b0(r0, r1, r2, r3);
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827d620;
L0827d4f6:
    if (r0 == 0) goto L0827d508;
L0827d4f8:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    r2 = 0x0832CCEDu;
    r3 = 0x00000314u;
    { int64_t _d = (int64_t)(r1) - (0x0000001Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000001Cu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
L0827d508:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56)) = (uint32_t)r3;
L0827d50c:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827d582;
L0827d512:
    { int64_t _d = (int64_t)(r5) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000004u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08281b4c(r0, r1, r2, r3);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    r7 = r0;
    { int64_t _d = (int64_t)(r5) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000006u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08281b4c(r0, r1, r2, r3);
    r8 = r5 + r0;
L0827d526:
    if (r7 != 0) goto L0827d53e;
L0827d528:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    r2 = 0x0832CCEDu;
    r3 = 0x00000358u;
    { int64_t _d = (int64_t)(r1) - (0x0000001Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000001Cu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r7;
    r0 = ext_082824b0(r0, r1, r2, r3);
    r5 = r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52)) = (uint32_t)r7;
    goto L0827d582;
L0827d53e:
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 70));
    { uint64_t _s = (uint64_t)(r7) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r6 = r6 - 0x00000004u;
    }
    if (!fC) {
        r6 = r6 & 0xFFFFu;
    }
    if (fC) {
        r6 = r7;
    }
    r1 = r6 + 0x00000009u;
    r0 = 0x00000000u;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r5 = 0x00000003u;
    }
    if (fC) {
        r5 = 0x00000002u;
    }
    r0 = ext_08281af0(r0, r1, r2, r3);
    r9 = r0;
    r10 = r0 + 0x00000009u;
    if (r0 != 0) goto L0827d58a;
L0827d568:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    r5 = 0x03FFFFF2u;
    r1 = r7;
    { int64_t _d = (int64_t)(r0) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000004u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08281b34(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    r1 = r8 - r0;
    r1 = r1 & 0xFFFFu;
    { int64_t _d = (int64_t)(r0) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000006u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08281b34(r0, r1, r2, r3);
L0827d582:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827d58a:
    r2 = r6;
    r1 = r8;
    r0 = r10;
    r0 = ext_08309de0(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 8)) = (uint8_t)r5;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 7)) = (uint8_t)r3;
    r1 = r6;
    r0 = r9 + 0x00000005u;
    r0 = ext_08281b34(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 980)) = r10;
    *(volatile uint32_t *)((uint8_t *)((_frame + 980)) + 4) = r6;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -2));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000001u;
    }
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    r1 = 0x00000036u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r0 = ext_0827c2b0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r6)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r7 = r7 & 0xFFFFu;
    r8 = r8 + r6;
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827d526;
L0827d5d6:
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827d5fa;
L0827d5dc:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56)) = (uint32_t)r10;
    r1 = r7;
    { int64_t _d = (int64_t)(r0) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000004u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08281b34(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    r1 = r8 - r0;
    r1 = r1 & 0xFFFFu;
    { int64_t _d = (int64_t)(r0) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000006u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08281b34(r0, r1, r2, r3);
    goto L0827d582;
L0827d5fa:
    r2 = 0x0832CCEDu;
    r3 = 0x034Fu;
    r1 = r9 - 0x00000013u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    r2 = 0x0832CCEDu;
    r3 = 0x00000350u;
    { int64_t _d = (int64_t)(r1) - (0x0000001Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000001Cu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52)) = (uint32_t)r3;
    goto L0827d582;
L0827d620:
    r5 = r0;
    goto L0827d582;
    return r0;
}
