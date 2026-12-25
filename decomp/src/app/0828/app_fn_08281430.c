/*
 * app_fn_08281430 -- S865 stock function at 0x08281430.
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
 * instruction stream (1 pointer-arg accesses, 1 arg fields, 0 global fields); 88 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 9/9 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08281430__08281430.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281af0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08281430(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08281430;
L08281430:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r4 = r1;
    r0 = 0x0830F840u;
    r1 = 0x06036BDCu;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r5 != 0) goto L08281452;
L08281444:
    r2 = 0x060DEA1Fu;
    r3 = 0x00000075u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000045u;
    r0 = r5;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08281452:
    { int64_t _d = (int64_t)(r4) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000009u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    if (!fZ) goto L08281464;
L08281458:
    r2 = 0x060DEA69u;
    r3 = 0x00000076u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000045u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08281464:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r7) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000010u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08281478;
L0828146a:
    r2 = 0x060DEAD9u;
    r3 = 0x00000079u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000045u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08281478:
    r3 = 0x0832D046u;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r7));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 + 0x00000009u;
    r0 = ext_08281af0(r0, r1, r2, r3);
    r8 = r0 + 0x00000009u;
    if (r0 == 0) goto L082814a6;
L0828148c:
    r2 = r6;
    r1 = r4;
    r0 = r8;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = r6;
    r2 = r8;
    r0 = r5;
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L082814a6:
    r1 = 0x06036B9Au;
    r0 = 0x0830F840u;
    r3 = r7;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = 0x03FFFFF2u;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
