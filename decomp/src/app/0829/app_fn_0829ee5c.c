/*
 * app_fn_0829ee5c -- S865 stock function at 0x0829EE5C.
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
 * instruction stream (7 pointer-arg accesses, 5 arg fields, 3 global fields); 39 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 7/7 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0829ee5c__0829ee5c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0829ee5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0829ee5c;
L0829ee5c:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r4 = r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -3));
    r0 = ext_082d0ab0(r0, r1, r2, r3);
    r3 = 0x142423F3u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r7 = r0;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829eeea;
L0829ee78:
    r1 = 0x000000EBu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Du;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd14(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829eef2;
L0829ee86:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = 0x142465F4u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 680));
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = r1 + r0;
    r6 = r6 + r4;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2)) = (uint16_t)r3;
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0xB0010000u;
    }
    if (fZ) {
        r7 = 0x142465F0u;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4)) = (uint32_t)r0;
    /* ittet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 260));
    }
    if (fZ) {
        r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    }
    if (!fZ) {
        r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 7));
    }
    if (fZ) {
        r2 = r2 + r7;
    }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = (r2 & ~0xF0000000u);
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 8)) = (uint32_t)r2;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 11));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 12)) = (uint8_t)r7;
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 13)) = (uint16_t)r6;
    *(volatile uint32_t *)((_frame + 988)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 988)) + 4) = r7;
    r1 = 0x060C3D76u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r0;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082abc2c(r0, r1, r2, r3);
L0829eee4:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829eee6:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0829eeea:
    r0 = r4;
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L0829eee4;
L0829eef2:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829eee6;
    return r0;
}
