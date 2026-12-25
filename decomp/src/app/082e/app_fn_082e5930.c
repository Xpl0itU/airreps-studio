/*
 * app_fn_082e5930 -- S865 stock function at 0x082E5930.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 13/13 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082e5930__082e5930.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e4e00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309180(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309470(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309bb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309c10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082e5930(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082e5930;
L082e5930:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x04025B98u;
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 948));
    r5 = r5 + r0;
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e5ac2;
L082e5944:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000001Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309bb0(r0, r1, r2, r3);
    r2 = 0x0000001Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 948)) = (uint32_t)r0;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000012u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309bb0(r0, r1, r2, r3);
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r0;
L082e5966:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x082E543Du;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e5ac6;
L082e597c:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309180(r0, r1, r2, r3);
    r6 = r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r0;
L082e5986:
    r8 = 0x00000000u;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint8_t)r8;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 36)) = (uint8_t)r8;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 5)) = (uint8_t)r8;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + r2;
    r1 = r5 + 0x00000009u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    r6 = 0xB0010000u;
    r0 = r9;
    { uint64_t _s = (uint64_t)(r1) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = ext_08309470(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 172));
    r0 = 0x083315B8u;
    r3 = (r3 | 0x00000001u);
    r11 = 0x00000001u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 172)) = (uint32_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1672)) = (uint8_t)r11;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1664)) = (uint8_t)r11;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1665)) = (uint8_t)r8;
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r10 = (r9 >> 5) & 0x00000001u;
    r1 = r9;
    r0 = ext_081e4e00(r0, r1, r2, r3);
    r1 = r10;
    r0 = 0x083315CEu;
    r0 = ext_081e4e00(r0, r1, r2, r3);
    r1 = r11;
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309bb0(r0, r1, r2, r3);
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0)) = (uint16_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint8_t)r11;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r3 = (r3 | ~0x0000007Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 11)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 14)) = (uint16_t)r3;
    r9 = (r9 >> 0) & 0x0000000Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 13)) = (uint8_t)r9;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1668));
    r3 = (r3 & ~0x00000020u) | ((r10 << 5) & 0x00000020u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1668)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1668));
    r3 = (r3 & ~0x00000040u) | ((r10 << 6) & 0x00000040u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1668)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 15));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = 0x083315E8u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    r2 = (r2 & ~0x00000007u) | ((r1 << 0) & 0x00000007u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r2 = (r2 & ~0x00000010u) | ((r10 << 4) & 0x00000010u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1803));
    r3 = (r3 | 0x000000C0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1803)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1802));
    r3 = (r3 & ~0x000000F0u) | ((r8 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1802)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r3 = (r3 >> 0) & 0x0000000Fu;
    r1 = (r1 & ~0x0000000Cu) | ((r3 << 2) & 0x0000000Cu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint8_t)r1;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 17));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    r1 = (r1 & 0x0000000Fu);
    r2 = (r2 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r2 = (r2 & 0x0000000Fu);
    r0 = ext_081e4e00(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 17));
    r3 = (r3 & 0x0000000Fu);
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (r11);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r11)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082e5aca;
L082e5aa4:
    r1 = 0x00000015u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082e5aa6:
    r0 = 0x0153u;
    r0 = ext_08309c10(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 7));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r0 = 0x08331614u;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_081e4e00(r0, r1, r2, r3);
L082e5ac2:
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082e5966;
L082e5ac6:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    goto L082e5986;
L082e5aca:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e5ad2;
L082e5ace:
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e5ad6;
L082e5ad2:
    r1 = 0x0000001Au;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082e5aa6;
L082e5ad6:
    r1 = 0x00000010u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082e5aa6;
    return r0;
}
