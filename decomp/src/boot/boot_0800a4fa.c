/*
 * boot_0800a4fa — boot-region function at 0x0800A4FA, promoted to C
 * (Task CN, 2026-12-14). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (104 seeded cases (0 skipped): AAPCS registers + non-stack memory identical (call-stubbed model); full block coverage 4/4; frame-private stack bytes differed in 104 case(s) (not gated, band model)), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: register-file simulation candidate (gen_band.py SIM backend via gen_bootregion_ce.py).
 * Proof record: decomp/cwork/results-bootregion-cn.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
#include <stddef.h>

__attribute__((section(".text.func_0800a4fa"), used))
uint32_t boot_0800a4fa(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint8_t _frame[2048];
    (void)_frame; (void)lr_;
    for (int _k = 0; _k < 2048; _k++) _frame[_k] = (uint8_t)((_k - 1024) & 0xFF);
    goto L0800a4fa;
L0800a4fa:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800a502:
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r5 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 += 8;
    if ((!fC || fZ)) goto L0800a51a;
L0800a50c:
    r1 = r1 + r6;
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = r5 * r1 + r4;
    r0 = r0 + r1;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800a51a:
    r4 = r5 * r6 + r4;
    r5 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r2 = r2 + r5;
    goto L0800a502;
    return r0;
}
