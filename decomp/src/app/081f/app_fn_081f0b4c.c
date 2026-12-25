/*
 * app_fn_081f0b4c -- S865 stock function at 0x081F0B4C.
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
 * instruction stream (6 pointer-arg accesses, 6 arg fields, 3 global fields); 48 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 14/14 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081f0b4c__081f0b4c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081effd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0142(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0514(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f05a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4646(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f7474(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f0b4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081f0b4c;
L081f0b4c:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x14230E48u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r4;
    r5 = r0;
    r0 = ext_081effd4(r0, r1, r2, r3);
    r8 = r0;
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f0be6;
L081f0b66:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f0be6;
L081f0b6a:
    r0 = ext_081f0142(r0, r1, r2, r3);
    if (r0 != 0) goto L081f0ba4;
L081f0b70:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081f0b72:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    *(volatile uint8_t *)((_frame + 996)) = (uint8_t)r4;
    if (r2 == 0) goto L081f0b9c;
L081f0b7a:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r1;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r1;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 964)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    r1 = r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000024u;
    r0 = ext_081f7474(r0, r1, r2, r3);
L081f0b9c:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L081f0ba4:
    r0 = r4;
    r0 = ext_081f0514(r0, r1, r2, r3);
    if (r0 == 0) goto L081f0be2;
L081f0bac:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint8_t *)((_frame + 998)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r8) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000003u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    *(volatile uint8_t *)((_frame + 997)) = (uint8_t)r6;
    *(volatile uint8_t *)((_frame + 999)) = (uint8_t)r3;
    if (!fZ) goto L081f0b70;
L081f0bc4:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 13));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 14));
    if (r6 != 0) goto L081f0bd6;
L081f0bca:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081f4646(r0, r1, r2, r3);
    r0 = ext_081f0654(r0, r1, r2, r3);
    goto L081f0b70;
L081f0bd6:
    r0 = r4;
    r0 = ext_081f4646(r0, r1, r2, r3);
    r0 = ext_081f05a0(r0, r1, r2, r3);
    goto L081f0b72;
L081f0be2:
    r4 = 0x00000009u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f0b72;
L081f0be6:
    r4 = 0x0000000Bu;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f0b9c;
    return r0;
}
