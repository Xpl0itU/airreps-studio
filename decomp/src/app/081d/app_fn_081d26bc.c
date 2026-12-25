/*
 * app_fn_081d26bc -- S865 stock function at 0x081D26BC.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 3 global fields); 134 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 12/12 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081d26bc__081d26bc.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d11ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d1588(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4bc8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4da8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308c40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d26bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d26bc;
L081d26bc:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    if (r0 == 0) goto L081d26d0;
L081d26c6:
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d27ac;
L081d26ca:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L081d26d0:
    r2 = r0;
    r1 = 0x06005B3Au;
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x14209AECu;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r6 != 0) goto L081d270a;
L081d26e0:
    r3 = r6;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000001Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000108u;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r2 = r6;
    r1 = 0xFFFFu;
    r0 = 0x00000108u;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r1 = 0x06005B7Du;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d2702:
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081d26ca;
L081d270a:
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r0 = 0x00000122u;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if (!fZ) goto L081d26ca;
L081d271c:
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Cu;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r4;
    r0 = ext_08309e40(r0, r1, r2, r3);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000010Au;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r3 = 0x09C4u;
    r4 = r3 * r0;
    r8 = *(volatile uint16_t *)((_frame + 991));
    r4 = r4 + 0x0006D800u;
    r4 = r4 + 0x000005D0u;
    r1 = r4;
    r0 = r8 * r6;
    r0 = ext_081d4bc8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000001Fu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r0 = 0x0000001Fu;
    }
    r3 = r0;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000001Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    r0 = 0x00000108u;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 980));
    r0 = ext_08308c40(r0, r1, r2, r3);
    r1 = 0x06005BD1u;
    r0 = 0x000003E8u;
    r3 = r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0 ? (r4 / r0) : 0;
    r0 = 0x08339318u;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = 0x06005C2Eu;
    r0 = 0x08339318u;
    r3 = r8;
    r2 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = r7;
    r1 = 0x06005C72u;
    r0 = 0x08339318u;
    r2 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000001Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000108u;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r1 = 0x06005CB9u;
    r3 = r0;
    r2 = r5;
    goto L081d2702;
L081d27ac:
    r1 = 0x06005D02u;
    r0 = 0x08339318u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x14209AE8u;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r6 != 0) goto L081d27e0;
L081d27bc:
    r3 = r6;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000003Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000194u;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r2 = r6;
    r1 = 0xFFFFu;
    r0 = 0x00000194u;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r1 = 0x06005D46u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d2702;
L081d27e0:
    r3 = 0x14209AE4u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x00000000u;
    }
    if (!fZ) {
        r2 = 0x00000008u;
    }
    r1 = 0x0000007Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000196u;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r0 = 0x0193u;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if (!fZ) goto L081d26ca;
L081d280c:
    r3 = 0x2710u;
    r4 = r3 * r4;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = *(volatile uint16_t *)((_frame + 991));
    r4 = r4 + 0x0009E000u;
    r4 = r4 + 0x00000B10u;
    r1 = r4;
    r0 = r8 * r6;
    r0 = ext_081d4bc8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000001Fu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r0 = 0x0000001Fu;
    }
    r3 = r0;
    r7 = r0;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000003Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000194u;
    r0 = ext_081d1588(r0, r1, r2, r3);
    r1 = 0x06005D9Au;
    r0 = 0x08339318u;
    r3 = 0x000003E8u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r3 ? (r4 / r3) : 0;
    r3 = r6;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = 0x06005DF8u;
    r0 = 0x08339318u;
    r3 = r8;
    r2 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = r7;
    r1 = 0x06005E3Du;
    r0 = 0x08339318u;
    r2 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000003Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000194u;
    r0 = ext_081d11ec(r0, r1, r2, r3);
    r1 = 0x06005E84u;
    r3 = r0;
    r2 = r5;
    goto L081d2702;
    return r0;
}
