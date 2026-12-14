/*
 * boot_0800521e — boot-region function at 0x0800521E, promoted to C
 * (Task CN, 2026-12-14). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (7 seeded cases (104 skipped): AAPCS registers + non-stack memory identical (call-stubbed model; steering contributed via 7 plan(s)); full block coverage 14/14; frame-private stack bytes differed in 7 case(s) (not gated, band model)), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: register-file simulation candidate (gen_band.py SIM backend via gen_bootregion_ce.py).
 * Proof record: decomp/cwork/results-bootregion-cn.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080031a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_080051ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b7b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b818(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b84c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b8d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800c140(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_0800521e"), used))
uint32_t boot_0800521e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800521e;
L0800521e:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = 0; /* mrs basepri_max: modelled 0 */
    { int64_t _d = (int64_t)(r7) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000010u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800523a;
L0800522c:
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* msr basepri, r3 (modelled no-op) */
    /* dmb (no observable effect in model) */
    /* isb (no observable effect in model) */
L0800523a:
    r4 = 0x04015000u;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1656));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08005250;
L08005244:
    r0 = r7;
    r0 = ext_0800b7b8(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08005250:
    r1 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1660));
    if (r1 != 0) goto L08005268;
L08005256:
    r2 = 0x000001AAu;
    r0 = r4 + 0x000004CCu;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1660)) = (uint8_t)r3;
L08005268:
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    r0 = ext_0800b818(r0, r1, r2, r3);
    r5 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1512));
    r5 = (r5 & 0x00000003u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08005280;
L08005278:
    r0 = *(uint32_t *)((_frame + 980));
    r0 = ext_0800b808(r0, r1, r2, r3);
L0800527e:
    goto L0800527e;
L08005280:
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(uint32_t *)((_frame + 980));
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1512)) = (uint8_t)r6;
    r0 = ext_0800b808(r0, r1, r2, r3);
    r0 = 0x00000034u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b84c(r0, r1, r2, r3);
    r3 = 0xA21E0000u;
    r0 = 0x00061A80u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint32_t)r5;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80)) = (uint32_t)r2;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 22)) = (uint8_t)r6;
    r0 = ext_080031a0(r0, r1, r2, r3);
    r2 = 0x00000084u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = 0x040155EAu;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r3 = 0x00001800u;
    r1 = (uint32_t)(uintptr_t)(_frame + 976);
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1656)) = (uint32_t)r6;
    *(uint16_t *)((_frame + 980)) = (uint16_t)r3;
    r0 = ext_080051ec(r0, r1, r2, r3);
    r3 = 0x01078000u;
    *(uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r6 = 0x0000003Du;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x00000004u;
L080052ca:
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r3 = 0x0000006Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    *(uint32_t *)((_frame + 984)) = (uint32_t)(uint32_t)(uintptr_t)(_frame + 976);
    *(uint32_t *)((_frame + 988)) = (uint32_t)r8;
    *(uint8_t *)((_frame + 980)) = (uint8_t)r3;
    r0 = ext_0800c140(r0, r1, r2, r3);
    r5 = (r0 & 0x000000FFu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08005318;
L080052ee:
    r0 = 0x000000C8u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b8d4(r0, r1, r2, r3);
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1512));
    r2 = 0xA21E0000u;
    r0 = 0x001E8480u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 80)) = (uint32_t)r5;
    r3 = (r3 & 0x000000FBu);
    r3 = (r3 | 0x00000004u);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 22)) = (uint8_t)r5;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1512)) = (uint8_t)r3;
    r0 = ext_080031a0(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1656)) = (uint32_t)r3;
    goto L08005244;
L08005318:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r6 = (r6 & 0x000000FFu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080052ca;
L08005320:
    goto L08005320;
    return r0;
}
