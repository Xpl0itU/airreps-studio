/*
 * app_fn_081E5378 -- S865 stock function at 0x081E5378.
 *
 * C conversion (Task HB, 2026-12-26) -- promoted to
 * C-semantic under the no-assembly rule. Acceptance is
 * behavioural equivalence on the emulator differential
 * runner, NOT byte identity.
 * Proof (ae2_probe VMA runner via the wired ae2run
 * daemon, formed-input cases, fresh Task HB run,
 * 2026-12-26): 48 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 7/7 (full).
 * HA production (tools/ha_produce.py): no HA production table entry was drawn by the deciding cases; the promotion rests on the formed chain with HA_EXT enabled (transport forms and/or produced locations in non-deciding cases).
 * Candidate generated locally by tools/gen_band.py
 * (sim backend); source of record for the proof is
 * cwork/fp-band1/sim/fn_081e5378__081e5378.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081dd958(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305498(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e5378(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e5378;
L081e5378:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(volatile uint32_t *)((_frame + 992)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r1;
    r0 = (uint32_t)(uintptr_t)(_frame + 992);
    r0 = ext_08305498(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r2 = r3 + 0x0000076Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    r1 = r3 - 0x00000078u;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r1) - (0x0000007Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000007Fu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16)) = (uint32_t)r2;
    if ((!fC || fZ)) goto L081e53a2;
L081e539c:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081e539e:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L081e53a2:
    r3 = r3 + 0x00000788u;
    *(volatile uint8_t *)((_frame + 1010)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    *(volatile uint8_t *)((_frame + 1008)) = (uint8_t)r2;
    *(volatile uint8_t *)((_frame + 1007)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    *(volatile uint8_t *)((_frame + 1006)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    *(volatile uint8_t *)((_frame + 1005)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint8_t *)((_frame + 1004)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    *(volatile uint8_t *)((_frame + 1009)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x14230341u;
    *(volatile uint16_t *)((_frame + 1012)) = (uint16_t)r3;
    r3 = 0x14230344u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 32));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    if (r3 != 0) goto L081e53ee;
L081e53de:
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    r0 = ext_081dd958(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e539c;
L081e53e8:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r0;
    goto L081e539e;
L081e53ee:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081e539e;
    return r0;
}
