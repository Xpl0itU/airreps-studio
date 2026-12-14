/*
 * boot_08004930 — boot-region function at 0x08004930, promoted to C
 * (Task CE, 2026-12-14). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (104 seeded cases (0 skipped): AAPCS registers + non-stack memory identical (call-stubbed model; steering contributed via 1 plan(s)); full block coverage 6/6; frame-private stack bytes differed in 104 case(s) (not gated, band model)), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: register-file simulation candidate (gen_band.py SIM backend via gen_bootregion_ce.py).
 * Proof record: decomp/cwork/results-bootregion-ce.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080048c0(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_08004930"), used))
uint32_t boot_08004930(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08004930;
L08004930:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = r1;
    r4 = r0;
    if (r0 == 0) goto L08004956;
L08004938:
    if (r1 == 0) goto L08004956;
L0800493a:
    r2 = (uint32_t)(uintptr_t)(_frame + 1008);
    r1 = (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000004u;
    r0 = r3;
    r0 = ext_080048c0(r0, r1, r2, r3);
    if (r0 != 0) goto L08004952;
L08004946:
    r2 = *(uint32_t *)((_frame + 1008));
    r3 = *(uint32_t *)((uint8_t *)((_frame + 1008)) + 4);
    r3 = r3 + r2;
    r3 = r3 - 0x00001000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
L08004952:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08004956:
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08004952;
    return r0;
}
