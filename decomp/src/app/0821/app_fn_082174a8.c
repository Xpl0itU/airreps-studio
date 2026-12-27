/*
 * app_fn_082174A8 -- S865 stock function at 0x082174A8.
 *
 * C conversion (Task HM, 2026-12-27) -- promoted to
 * C-semantic under the no-assembly rule. Acceptance is
 * behavioural equivalence on the emulator differential
 * runner, NOT byte identity.
 * Proof (ae2_probe VMA runner via the wired ae2run
 * daemon, formed-input cases, fresh Task HM run,
 * 2026-12-27): 91 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 16/16 (full).
 * Mechanism: Task HM item 3: deciding cases call a global getter through a veneer; the drawn return was previously materialised as a bare call-model value the original never produces. The getter is now modelled from its body (_getter_model): the draw is materialised as a poke at the getter's RAM global and the declared callee executes on both sides.
 * Candidate generated locally by tools/gen_band.py
 * (sim backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_082174a8__082174a8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08219828(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082174a8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082174a8;
L082174a8:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r1;
    r5 = r0;
    r0 = ext_081fdb00(r0, r1, r2, r3);
    r7 = r0;
    r0 = ext_082186b0(r0, r1, r2, r3);
    r3 = 0xF815000Fu;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082174c4;
L082174c0:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    goto L082174d0;
L082174c4:
    r3 = 0xF8150010u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082174c0;
L082174ca:
    r3 = 0xF8150011u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082174c0;
L082174d0:
    _res = (r7 & 0x000000BFu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082174e2;
L082174d6:
    if (r5 == 0) goto L08217502;
L082174d8:
    r1 = r5;
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082174dc:
    r0 = ext_082186b8(r0, r1, r2, r3);
    r4 = r0;
L082174e2:
    if (r4 == 0) goto L082174ee;
L082174e4:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    _res = (r3 & 0x00000002u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = 0x00000000u;
    }
L082174ee:
    r1 = 0x0607A4D6u;
    r0 = 0x08339484u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r6;
    r3 = r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08217502:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082174e4;
L08217506:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08219828(r0, r1, r2, r3);
    if (r0 == 0) goto L08217518;
L0821750e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    if (r3 == 0) goto L08217518;
L08217512:
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082174dc;
L08217518:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082174dc;
    return r0;
}
