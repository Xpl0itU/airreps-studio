/*
 * app_fn_0825f1e8 -- S865 stock function at 0x0825F1E8. Not a census row: a Ghidra-only entry in the CM4 app segment, adjudicated as an out-of-census candidate.
 *
 * C conversion (Task GE, 2026-12-22) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GE run, 2026-12-22): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 9/9 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0825f1e8__0825f1e8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0825f1e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0825f1e8;
L0825f1e8:
    { int64_t _d = (int64_t)(r0) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Fu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0825f1f8;
L0825f1ec:
    r3 = r0;
    r1 = 0x060BAE74u;
    r0 = 0x08339008u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L0825f1f8:
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x1423B3ACu;
    if ((!fC || fZ)) goto L0825f224;
L0825f1fe:
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 29)) = (uint8_t)r2;
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
L0825f204:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 30)) = (uint8_t)r2;
L0825f206:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 29));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 31)) = (uint8_t)r0;
    { int64_t _d = (int64_t)(r2) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Fu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r2 = 0x0000000Fu;
    }
    if ((fC && !fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 29)) = (uint8_t)r2;
    }
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36)) = (uint32_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 32)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 33)) = (uint8_t)r0;
    return r0;
L0825f224:
    if (r0 == 0) goto L0825f22e;
L0825f226:
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 29)) = (uint8_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0825f204;
L0825f22e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 29)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 30)) = (uint8_t)r0;
    goto L0825f206;
    return r0;
}
