/*
 * boot_08005ce8 — boot-region function at 0x08005CE8, promoted to C
 * (Task CN, 2026-12-14). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (105 seeded cases (0 skipped): AAPCS registers + non-stack memory identical (call-stubbed model; steering contributed via 1 plan(s)); full block coverage 8/8; frame-private stack bytes differed in 105 case(s) (not gated, band model)), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: register-file simulation candidate (gen_band.py SIM backend via gen_bootregion_ce.py).
 * Proof record: decomp/cwork/results-bootregion-cn.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080032d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005564(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005780(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005e48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b38(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_08005ce8"), used))
uint32_t boot_08005ce8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08005ce8;
L08005ce8:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r4 = r1;
    r2 = 0x0000001Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Cu;
    *(uint32_t *)((_frame + 976)) = (uint32_t)r1;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r3 = ~0x000000FFu;
    *(uint32_t *)((_frame + 972)) = (uint32_t)r3;
    if (r4 != 0) goto L08005d0a;
L08005d04:
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08005d06:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08005d0a:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08005d04;
L08005d0e:
    r0 = r5;
    r0 = ext_08005e48(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r0)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((fC && !fZ)) {
        r4 = r0 & 0xFFu;
    }
    { int64_t _d = (int64_t)(r4) - (0x0000001Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000001Bu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08005d04;
L08005d1e:
    r2 = r4;
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r0 = ext_08008b1c(r0, r1, r2, r3);
    r2 = *(uint32_t *)((_frame + 972));
    r1 = r4;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r0 = ext_080032d4(r0, r1, r2, r3);
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + r2;
    *(uint32_t *)((_frame + 972)) = (uint32_t)r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000024u;
    r0 = ext_08008b1c(r0, r1, r2, r3);
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08005564(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x000000FCu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000FCu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08005d06;
L08005d4e:
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08005780(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08005d06;
L08005d58:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08005564(r0, r1, r2, r3);
    goto L08005d06;
    return r0;
}
