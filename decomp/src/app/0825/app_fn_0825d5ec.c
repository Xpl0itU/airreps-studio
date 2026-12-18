/*
 * app_fn_0825d5ec -- S865 CM4, span 842.
 *
 * Task FA: full-chain PASS at full coverage.
 * std PASS (128 seeded cases, 128 completed); gen 148
 * compared, gen2 96 compared, bespoke 16 compared
 * (CQ 3 + HAND 13 in verify_ej.py), zero failures,
 * 46/46 basic blocks covered on the original.
 * The residuals were the [buf+3] halfword > 0xe
 * parse: an ext_083056a8 compare cascade steered by
 * per-occurrence return sequences, with the computed
 * length set by the signed [buf+6] byte and the
 * [buf+7] == 0x10 selector, [buf+10] arming the
 * 0x0825d7a4 / 0x0825d7f6 sub-arms, and the flag byte
 * at 0x1423b2f8 poked 0 for 0x0825d778. Class:
 * coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08259ef4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825d398(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825d46c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825d54c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825d5c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08261778(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08261890(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309090(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083096b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_0825d5ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0825d5ec;
L0825d5ec:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x0830AFB2u;
    r7 = 0x1423B37Cu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r0;
    r8 = r0;
    { int64_t _d = (int64_t)(r2) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000005u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint16_t *)((_frame + 932)) = (uint16_t)r0;
    *(volatile uint8_t *)((_frame + 934)) = (uint8_t)r3;
    if ((fC && !fZ)) goto L0825d61a;
L0825d60a:
    r1 = 0x060B910Bu;
    r0 = 0x08339008u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L0825d614:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L0825d61a:
    r0 = r2;
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r2;
    r0 = ext_083096b0(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825d614;
L0825d62a:
    r2 = *(volatile uint32_t *)((_frame + 920));
    r1 = *(volatile uint32_t *)((uint8_t *)((_frame + 920)) + 4);
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000000Cu;
    r0 = r6;
    r0 = ext_083056a8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825d6b0;
L0825d640:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0825d6b8;
L0825d64a:
    r3 = 0x00000022u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 980)) = (uint16_t)r3;
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r6 + 6)));
    { uint64_t _s = (uint64_t)(r6) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r3 = 0x00000004u;
    }
    if ((fN != fV)) {
        r3 = 0x00000005u;
    }
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000003Cu;
    r0 = r0 + r3;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L0825d6b0;
L0825d66c:
    r2 = r0;
    r1 = 0x060B916Eu;
    r0 = 0x08339008u;
    r4 = 0x1423B308u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = 0x14207F67u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x000001E8u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 13)) = (uint8_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint16_t)r3;
    r0 = ext_08259ef4(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r1 = 0x060B91BDu;
    r0 = 0x08339008u;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = r5;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint16_t)r3;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = 0x14207D6Eu;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 13)) = (uint8_t)r3;
    r2 = 0x000001D0u;
    r0 = ext_08259ef4(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint16_t)r3;
L0825d6b0:
    r0 = r6;
    r0 = ext_08309090(r0, r1, r2, r3);
    goto L0825d614;
L0825d6b8:
    { int64_t _d = (int64_t)(r3) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Eu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0825d92a;
L0825d6be:
    r1 = 0x0A04051Au;
    r2 = 0x0102051Au;
    *(volatile uint32_t *)((_frame + 936)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r2;
    r2 = r2 + 0x1EE00000u;
    r2 = r2 + 0x001F0000u;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r2;
    r2 = r2 + 0x20000000u;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r2;
    r2 = r2 + 0xC0000000u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r2 = 0x0104051Au;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r2;
    r2 = r2 - 0x01020000u;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    r2 = 0x083179D4u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r0;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r4 + 3));
    r0 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r4 = (uint32_t)_ea;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint16_t *)((_frame + 968)) = (uint16_t)r2;
    r2 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000034u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = r1;
    r2 += 8;
    r2 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r6 + 6)));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r2 = 0x00000001u;
    }
    if ((fN != fV)) {
        r2 = 0x00000002u;
    }
    { uint64_t _s = (uint64_t)(r6) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r1) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r4));
    { int64_t _d = (int64_t)(r4) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000010u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = r3 - 0x00000003u;
    }
    if (!fZ) {
        r4 = r3 + 0xFFFFFFFFu;
    }
    r0 = r2 & 0xFFFFu;
    r4 = r4 - r0;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r5 = r2 + 0x00000003u;
    }
    r4 = r4 & 0xFFFFu;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r5 = r5 + r1;
    }
    { int64_t _d = (int64_t)(r4) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Du)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0825d74e;
L0825d72e:
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000034u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_083056a8(r0, r1, r2, r3);
    if (r0 != 0) goto L0825d74e;
L0825d73a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r1 = 0x060B91FBu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0825d740:
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
L0825d746:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r0 = (r0 & 0x0000003Fu);
    goto L0825d82e;
L0825d74e:
    { int64_t _d = (int64_t)(r4) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Bu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0825d78e;
L0825d752:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L0825d78e;
L0825d760:
    r1 = 0x060B9254u;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r0 = (r0 & 0x0000003Fu);
    r0 = ext_0825d46c(r0, r1, r2, r3);
    r3 = 0x1423B2F8u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r2 != 0) goto L0825d786;
L0825d778:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r1;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = r0;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) + 4) = r1;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint16_t)r2;
L0825d786:
    r0 = r8;
    r0 = ext_08261778(r0, r1, r2, r3);
    goto L0825d6b0;
L0825d78e:
    { int64_t _d = (int64_t)(r4) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000009u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0825d91e;
L0825d794:
    { uint64_t _s = (uint64_t)(r5) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000020u;
    r0 = r7;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r9 = r0;
    if (r0 != 0) goto L0825d7d0;
L0825d7a4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r3 = (r3 & 0x0000003Fu);
    { int64_t _d = (int64_t)(r3) - (0x00000011u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000011u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0825d7d0;
L0825d7ae:
    r2 = r0;
    r1 = 0x060B929Eu;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r0 = (r0 & 0x0000003Fu);
    r0 = ext_0825d46c(r0, r1, r2, r3);
    r3 = 0x1423B2F8u;
    r0 = r8;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r9;
    r0 = ext_08261890(r0, r1, r2, r3);
    goto L0825d6b0;
L0825d7d0:
    { int64_t _d = (int64_t)(r4) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000009u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0825d91e;
L0825d7d6:
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000010u;
    r0 = r7;
    r0 = ext_083056a8(r0, r1, r2, r3);
    if (r0 != 0) goto L0825d7ea;
L0825d7e2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r1 = 0x060B92E7u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0825d740;
L0825d7ea:
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000014u;
    r0 = r7;
    r0 = ext_083056a8(r0, r1, r2, r3);
    if (r0 != 0) goto L0825d834;
L0825d7f6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r1 = 0x060B9341u;
    r0 = 0x08339008u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r2 = (r3 & 0x0000000Fu);
    { int64_t _d = (int64_t)(r2) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Eu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & 0x0000003Fu);
    if (!fZ) goto L0825d82c;
L0825d810:
    r4 = 0x083179DBu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r2 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000003Cu;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = r1;
    r2 += 8;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r0;
    r1 = 0x0000000Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000003Cu;
    *(volatile uint8_t *)((_frame + 991)) = (uint8_t)r3;
    r0 = ext_0825d398(r0, r1, r2, r3);
    goto L0825d6b0;
L0825d82c:
    r0 = r3;
L0825d82e:
    r0 = ext_0825d46c(r0, r1, r2, r3);
    goto L0825d6b0;
L0825d834:
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000018u;
    r0 = r7;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L0825d85a;
L0825d842:
    r1 = 0x060B93A2u;
L0825d844:
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r0 = (r0 & 0x0000003Fu);
    r0 = ext_0825d46c(r0, r1, r2, r3);
    r0 = ext_0825d54c(r0, r1, r2, r3);
    goto L0825d6b0;
L0825d85a:
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000001Cu;
    r0 = r7;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L0825d86c;
L0825d868:
    r1 = 0x060B93EEu;
    goto L0825d844;
L0825d86c:
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000020u;
    r0 = r7;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L0825d894;
L0825d87a:
    r1 = 0x060B9441u;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r0 = (r0 & 0x0000003Fu);
    r0 = ext_0825d46c(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0825d5c4(r0, r1, r2, r3);
    goto L0825d6b0;
L0825d894:
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000024u;
    r0 = r7;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L0825d90c;
L0825d8a2:
    r1 = 0x060B948Cu;
L0825d8a4:
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0825d746;
L0825d90c:
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000028u;
    r0 = r7;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L0825d91e;
L0825d91a:
    r1 = 0x060B94E3u;
    goto L0825d8a4;
L0825d91e:
    r1 = 0x060B953Cu;
    r0 = 0x08339008u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0825d6b0;
L0825d92a:
    r1 = 0x060B9590u;
    r0 = 0x08339008u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0825d6b0;
    return r0;
}
