/*
 * app_fn_082130B0 -- S865 stock function at 0x082130B0.
 *
 * C conversion (Task HM, 2026-12-27) -- promoted to
 * C-semantic under the no-assembly rule. Acceptance is
 * behavioural equivalence on the emulator differential
 * runner, NOT byte identity.
 * Proof (ae2_probe VMA runner via the wired ae2run
 * daemon, formed-input cases, fresh Task HM run,
 * 2026-12-27): 105 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 10/10 (full).
 * Mechanism: promoted under the Task HM chain (see RESULTS-HM for the item census this record belongs to).
 * Candidate generated locally by tools/gen_band.py
 * (sim backend); source of record for the proof is
 * cwork/fp-band1/sim/fn_082130b0__082130b0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ff2dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff8f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08201060(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4ae(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288c10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288c64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082130b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082130b0;
L082130b0:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = r0;
    r6 = r0;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r1;
    r0 = 0x08339484u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r1;
    r1 = 0x060761BEu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r7;
    *(volatile uint16_t *)((_frame + 984)) = (uint16_t)r7;
    r0 = ext_08288c64(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L082130e8;
L082130d8:
    r2 = r0;
    r1 = 0x0607620Bu;
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x03FFFFF1u;
L082130e4:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082130e8:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Cu;
    r0 = 0x00000100u;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08213120;
L082130f8:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000014u;
    *(volatile uint32_t *)((_frame + 988)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 988)) + 4) = r7;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r7;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r3 = 0x00000100u;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000014u;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r0 = ext_081ff8f0(r0, r1, r2, r3);
    r1 = 0x0607625Bu;
    r3 = r0;
    r2 = r4;
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
L08213120:
    r0 = r5;
    r0 = ext_08201060(r0, r1, r2, r3);
    if (r0 == 0) goto L08213136;
L08213128:
    r4 = (r4 | 0x00000080u);
L0821312c:
    r1 = r4;
    r0 = r6;
    r0 = ext_08288c10(r0, r1, r2, r3);
    goto L082130e4;
L08213136:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Cu;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08213128;
L08213144:
    goto L0821312c;
    return r0;
}
