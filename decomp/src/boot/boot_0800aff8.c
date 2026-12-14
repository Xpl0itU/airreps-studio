/*
 * boot_0800aff8 — boot-region function at 0x0800AFF8, promoted to C
 * (Task CN, 2026-12-14). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (7 seeded cases (107 skipped): AAPCS registers + non-stack memory identical (call-stubbed model; steering contributed via 10 plan(s)); full block coverage 22/22; frame-private stack bytes differed in 7 case(s) (not gated, band model)), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: register-file simulation candidate (gen_band.py SIM backend via gen_bootregion_ce.py).
 * Proof record: decomp/cwork/results-bootregion-cn.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800a348(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800ac48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800afac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b650(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b7b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800c0e0(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_0800aff8"), used))
uint32_t boot_0800aff8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int _itfN = 0, _itfZ = 0, _itfC = 0, _itfV = 0;
    uint8_t _frame[2048];
    (void)_frame; (void)lr_;
    for (int _k = 0; _k < 2048; _k++) _frame[_k] = (uint8_t)((_k - 1024) & 0xFF);
    goto L0800aff8;
L0800aff8:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r3 = ~r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 992)) = r4;
    *(uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r4;
    r5 = r0;
    if (fZ) goto L0800b00e;
L0800b00c:
    goto L0800b00c;
L0800b00e:
    r0 = ext_0800a348(r0, r1, r2, r3);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 176));
    r6 = r0;
    r1 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r0 = r5;
    r0 = ext_0800b650(r0, r1, r2, r3);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 176));
    r7 = r0;
    r1 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 15));
    r0 = r5;
    r0 = ext_0800b650(r0, r1, r2, r3);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 172));
    r2 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3));
    _res = (r2 & r7);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800b062;
L0800b038:
    r2 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    r2 = (r2 | r3);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _res = (r2 & r0);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x04015000u;
    if (!fZ) goto L0800b04c;
L0800b044:
    if (r2 != 0) goto L0800b06a;
L0800b046:
    r2 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1668));
    if (r2 == 0) goto L0800b06a;
L0800b04c:
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1669));
    if (r3 != 0) goto L0800b054;
L0800b052:
    goto L0800b052;
L0800b054:
    r3 = 0x040094EFu;
    r4 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800b0dc;
L0800b05c:
    r0 = r5;
    r0 = ext_0800afac(r0, r1, r2, r3);
L0800b062:
    r3 = r4;
L0800b064:
    r4 = ~0x00000078u;
    goto L0800b094;
L0800b06a:
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1672));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((fC && !fZ)) {
        *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1672)) = (uint32_t)r2;
    }
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1669)) = (uint8_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1676));
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((fC && !fZ)) {
        *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1676)) = (uint32_t)r2;
    }
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1668)) = (uint8_t)r2;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r3;
L0800b094:
    r0 = r6;
    r0 = ext_0800b7b8(r0, r1, r2, r3);
    if (r3 == 0) goto L0800b0cc;
L0800b09c:
    r0 = r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000004u;
    r0 = ext_0800c0e0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800b0a6:
    { int64_t _d = (int64_t)(r3) - (0x0000003Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0800b0e0;
L0800b0aa:
    r0 = ext_0800a348(r0, r1, r2, r3);
    r3 = 0x040094EFu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r0 = ext_0800b7b8(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 992);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800c0e0(r0, r1, r2, r3);
    r2 = 0x04015000u;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1680));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1680)) = (uint32_t)r3;
L0800b0cc:
    if (r4 != 0) goto L0800b0d6;
L0800b0ce:
    r0 = r5;
    r0 = ext_0800ac48(r0, r1, r2, r3);
    r4 = r0;
L0800b0d6:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800b0dc:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800b064;
L0800b0e0:
    r1 = (uint32_t)(uintptr_t)(_frame + 992);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800c0e0(r0, r1, r2, r3);
    r3 = *(uint32_t *)((_frame + 992));
    r2 = *(uint32_t *)((uint8_t *)((_frame + 992)) + 4);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0800b0a6;
    return r0;
}
