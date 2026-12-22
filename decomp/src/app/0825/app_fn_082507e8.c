/*
 * app_fn_082507e8 -- S865 stock function at 0x082507E8.
 *
 * C conversion (Task GC, 2026-12-22) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GC run, 2026-12-22): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 17/17 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082507e8__082507e8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08253972(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082507e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082507e8;
L082507e8:
    { int64_t _d = (int64_t)(r1) - (0x00000100u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000100u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(_frame + 1016) = r3;
    *(uint32_t *)(_frame + 1020) = lr_;
    if (fZ) goto L08250830;
L082507f0:
    if ((fC && !fZ)) goto L08250816;
L082507f2:
    { int64_t _d = (int64_t)(r1) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000040u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08250828;
L082507f6:
    if ((fC && !fZ)) goto L08250804;
L082507f8:
    { int64_t _d = (int64_t)(r1) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000010u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08250808;
L082507fc:
    { int64_t _d = (int64_t)(r1) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000020u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08250830;
L08250800:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08250802:
    r3 = *(uint32_t *)(_frame + 1016);
    return r0;
L08250804:
    { int64_t _d = (int64_t)(r1) - (0x00000080u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000080u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08250800;
L08250808:
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2;
L0825080e:
    r0 = ext_08253972(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08250802;
L08250816:
    { int64_t _d = (int64_t)(r1) - (0x00000400u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000400u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08250838;
L0825081c:
    { int64_t _d = (int64_t)(r1) - (0x00000800u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000800u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08250828;
L08250822:
    { int64_t _d = (int64_t)(r1) - (0x00000200u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000200u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08250800;
L08250828:
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0825080e;
L08250830:
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0825080e;
L08250838:
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0825080e;
    return r0;
}
