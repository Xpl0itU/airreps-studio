/*
 * boot_0800a47c — boot-region function at 0x0800A47C, promoted to C
 * (Task CN, 2026-12-14). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (8 seeded cases (103 skipped): AAPCS registers + non-stack memory identical (call-stubbed model; steering contributed via 7 plan(s)); full block coverage 3/3; frame-private stack bytes differed in 8 case(s) (not gated, band model)), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: register-file simulation candidate (gen_band.py SIM backend via gen_bootregion_ce.py).
 * Proof record: decomp/cwork/results-bootregion-cn.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800a40c(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_0800a47c"), used))
uint32_t boot_0800a47c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800a47c;
L0800a47c:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800a484:
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r0 = *(uint16_t *)(((uint8_t *)(uintptr_t)r4 + 198));
    *(uint32_t *)((_frame + 992)) = (uint32_t)r5;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Fu;
    { uint64_t _s = (uint64_t)(r1) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = ext_0800a40c(r0, r1, r2, r3);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 172));
    r2 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(uint8_t *)((_frame + 1007));
    _res = (r2 & r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800a484;
L0800a4a8:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
