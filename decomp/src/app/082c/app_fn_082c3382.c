/*
 * app_fn_082c3382 -- S865 stock function at 0x082C3382.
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
 * instruction stream (2 pointer-arg accesses, 1 arg fields, 0 global fields); 22 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 9/9 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082c3382__082c3382.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082c3198(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082c3382(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082c3382;
L082c3382:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r2;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r3;
    r7 = r1;
    r1 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + r2;
    r0 = ext_08309de0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000000Au)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r5;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r4 = 0x0000000Au;
    }
    { uint64_t _s = (uint64_t)(r4) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r5) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000000Fu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 & 0xFFu;
    if ((!fC || fZ)) goto L082c3408;
L082c33a8:
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = (uint32_t)(uintptr_t)(_frame + 968);
    r0 = ext_08309de0(r0, r1, r2, r3);
    goto L082c33c6;
L082c33b4:
    { int64_t _d = (int64_t)(r5) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r1)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082c33e0;
L082c33b8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r0));
L082c33ba:
    *(volatile uint8_t *)((_frame + 968 + r0)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L082c33c0:
    { int64_t _d = (int64_t)(r0) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000010u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0 & 0xFFu;
    if (!fZ) goto L082c33b4;
L082c33c6:
    r3 = *(volatile uint8_t *)((_frame + 999));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = (r4 ^ r3);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r3 = *(volatile uint32_t *)((_frame + 1024));
    *(volatile uint8_t *)((_frame + 999)) = (uint8_t)r4;
    r0 = (uint32_t)(uintptr_t)(_frame + 968);
    r0 = ext_082c3198(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082c33e0:
    r3 = 0x0000000Fu - r5;
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r3 = r5 + r3;
    }
    if ((!fZ && (fN == fV))) {
        r3 = r5 + 0x00000005u;
    }
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000020u;
    }
    if ((fN != fV)) {
        r3 = r4 ? (r1 / r4) : 0;
    }
    if ((fN != fV)) {
        r3 = r1 - r4 * r3;
    }
    if ((fN != fV)) {
        r3 = r2 + (r3 & 0xFFu);
    }
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r0));
    }
    if ((fN != fV)) {
        r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -32));
    }
    goto L082c33ba;
L082c3408:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r6) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r5)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L082c33c0;
    return r0;
}
