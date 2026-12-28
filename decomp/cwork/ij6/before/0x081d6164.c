/*
 * app_fn_081d6164 -- S865 stock function at 0x081D6164.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 14 global fields); 47 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 5/5 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081d6164__081d6164.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d1588(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4c04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4cd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4d40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d6164(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d6164;
L081d6164:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x14209EF1u;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r0 = 0x2002u;
    r0 = ext_081d4cd8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d61f0;
L081d617c:
    r6 = 0x14209F1Cu;
    r4 = 0x14209F12u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x14209F1Au;
    }
    if (!fZ) {
        r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    }
    if (fZ) {
        r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    }
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r0 = ext_081d4c04(r0, r1, r2, r3);
    r7 = 0x03FFu;
    { int64_t _d = (int64_t)(r0) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r7)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r0 = r7;
    }
    r0 = r0 & 0xFFFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 984)) = (uint16_t)r0;
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r0;
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r0;
    *(volatile uint16_t *)((_frame + 996)) = (uint16_t)r0;
    if (!fZ) goto L081d61e4;
L081d61bc:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_081d4c04(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r7)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r0 = r7;
    }
    r0 = r0 & 0xFFFFu;
    *(volatile uint16_t *)((_frame + 986)) = (uint16_t)r0;
    *(volatile uint16_t *)((_frame + 990)) = (uint16_t)r0;
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r0;
    *(volatile uint16_t *)((_frame + 998)) = (uint16_t)r0;
L081d61e4:
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r0 = 0x2002u;
    r0 = ext_081d4d40(r0, r1, r2, r3);
L081d61f0:
    r2 = 0x14209E00u;
    r1 = *(volatile uint16_t *)((_frame + 988));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 42)) = (uint16_t)r1;
    r1 = *(volatile uint16_t *)((_frame + 992));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 52)) = (uint16_t)r1;
    r1 = *(volatile uint16_t *)((_frame + 996));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 62)) = (uint16_t)r1;
    r1 = *(volatile uint16_t *)((_frame + 986));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 40)) = (uint16_t)r1;
    r1 = *(volatile uint16_t *)((_frame + 990));
    r3 = *(volatile uint16_t *)((_frame + 984));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 50)) = (uint16_t)r1;
    r1 = *(volatile uint16_t *)((_frame + 998));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 32)) = (uint16_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 70)) = (uint16_t)r1;
    r0 = 0x00000310u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x03FFu;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r3;
    r2 = 0x0000000Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000310u;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 988));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x03FFu;
    r0 = 0x0312u;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r3;
    r2 = 0x0000000Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0312u;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 992));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x03FFu;
    r0 = 0x00000314u;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r3;
    r2 = 0x0000000Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000314u;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 996));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x03FFu;
    r0 = 0x0316u;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000000Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r3;
    r0 = 0x0316u;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
