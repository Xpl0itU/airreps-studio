/*
 * app_fn_08215a38 -- S865 CM4, span 1218.
 *
 * Task FA2: full-chain PASS at full coverage.
 * std PASS (128 seeded cases, 128 completed); gen 148
 * compared, gen2 96 compared, bespoke 32 compared
 * (CQ 1 + HAND 31 in verify_ej.py), zero failures,
 * 64/64 basic blocks covered on the original.
 * An r0-selector dispatcher: the HAND cases form the
 * entry gate (ext_081fdb00() & 0xbf == 0), every TBH
 * selector 0x3c001200..0x3c001208 with its sub-struct
 * and getter variants, the 0x10000101 / 0x28000001 /
 * 0x58000001 / 0x58000002 / 0x58000004 selector bodies
 * (callee writes modelled per occurrence for the
 * buffer-forming helpers), and the 0x58000001 body's
 * object graph (sl/fp) including the [fp+0x88]
 * indirect call under the FB indirect-call model.
 * Three pass-through stub leaks of stack addresses
 * (ext_08215254, ext_08215124, ext_082e68e4 called
 * with r0 = sp+0x78 and exiting via bec) are modelled
 * to fixed returns in their cases. Class:
 * coverage-partial.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fda92(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08215124(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08215254(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082152f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08215338(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082156e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082157e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08215924(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08219020(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08219344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f954(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285194(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285384(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828dde0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e6840(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e6876(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e68e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e6b7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

static int _shc;
static inline __attribute__((always_inline)) uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline __attribute__((always_inline)) uint32_t sh_rrx(uint32_t v, uint32_t c)
{   _shc = (int)(v & 1u); return (c << 31) | (v >> 1); }
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t app_fn_08215a38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08215a38;
L08215a38:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = (r0 & 0xFF000000u);
    r6 = r0;
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r1;
    r5 = r2;
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r3;
    r0 = ext_081fdb00(r0, r1, r2, r3);
    r4 = (r0 & 0x000000BFu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08215c38;
L08215a56:
    r3 = 0x3C001208u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08215aca;
L08215a5c:
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08215aa6;
L08215a62:
    r3 = 0x10000101u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08215de0;
L08215a6a:
    r3 = 0x28000001u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08215e2a;
L08215a72:
    r3 = *(volatile uint32_t *)((_frame + 872));
    { int64_t _d = (int64_t)(r3) - (0x3C000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x3C000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08215a8c;
L08215a7a:
    { int64_t _d = (int64_t)(r3) - (0x58000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x58000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08215a8c;
L08215a80:
    r3 = 0x10000101u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08215a8c;
L08215a86:
    r3 = 0x28000001u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08215a9e;
L08215a8c:
    r3 = *(volatile uint32_t *)((_frame + 880));
    r1 = 0x06079174u;
    r0 = 0x08339484u;
    *(volatile uint32_t *)((_frame + 840)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 840)) + 4) = r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
L08215a9e:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08215aa6:
    r3 = r6 + 0xC4000000u;
    r3 = r3 - 0x00001200u;
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08215c38;
L08215ab4:
    switch (r3) {
    case 0: goto L08215bf0;
    case 1: goto L08215be6;
    case 2: goto L08215c04;
    case 3: goto L08215bf8;
    case 4: goto L08215c3c;
    case 5: goto L08215c08;
    case 6: goto L08215cf4;
    case 7: goto L08215ce8;
    case 8: goto L08215d24;
    default: return r0; }
L08215aca:
    r3 = 0x58000002u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08215dce;
L08215ad2:
    { uint64_t _s = (uint64_t)(r3) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08215da2;
L08215ada:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08215a72;
L08215ae0:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    *(volatile uint16_t *)((_frame + 924)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint16_t *)((_frame + 926)) = (uint16_t)r4;
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0xFFFFFFFFu;
    }
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r0 = ext_082186b0(r0, r1, r2, r3);
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r5 = r0;
    *(volatile uint32_t *)((_frame + 892)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 892)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 900)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 900)) + 4) = r4;
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08215c38;
L08215b20:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 16));
    r7 = (r7 & 0x00000003u);
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08215c38;
L08215b2e:
    r0 = r10 + 0x00000004u;
    r0 = ext_081fda92(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r8) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r0)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 876)) = (uint32_t)r0;
    if (!fZ) goto L08215c38;
L08215b3c:
    r3 = *(volatile uint32_t *)((_frame + 916));
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 72));
    r3 = (r3 & ~0xFC000000u);
    r0 = (uint32_t)(uintptr_t)(_frame + 840) + 0x0000004Cu;
    r9 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000050u;
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    r0 = ext_08219344(r0, r1, r2, r3);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000034u;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r0 = ext_082e6b7c(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000034u;
    r10 = r0;
    r2 = r7;
    r0 = r1;
    r0 = ext_082e6840(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 44));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r5 + 0x00000014u;
    if (!fZ) goto L08215d42;
L08215b7a:
    r1 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000034u;
    r2 = r3;
    r0 = r1;
    *(volatile uint32_t *)((_frame + 884)) = (uint32_t)r3;
    r0 = ext_082e6840(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 884));
    r2 = r10;
    r1 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000034u;
    r0 = r8;
    r0 = ext_082e6876(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 136));
    r0 = r11;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 40)) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)((_frame + 916));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 928));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 932));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
L08215ba8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 40));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 876));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 44));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = r5 + 0x000000D0u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r8;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    *(volatile uint32_t *)((_frame + 844)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    *(volatile uint32_t *)((_frame + 840)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32));
    r1 = 0x06078ECFu;
    r0 = 0x08339484u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r3 = *(volatile uint32_t *)((_frame + 900));
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = 0x00000001u;
    }
    r0 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000078u;
    r0 = ext_08215338(r0, r1, r2, r3);
    goto L08215c38;
L08215be6:
    r0 = r5;
    r0 = ext_082157e4(r0, r1, r2, r3);
L08215bec:
    r4 = r0;
    goto L08215a72;
L08215bf0:
    r0 = r5;
    r0 = ext_082156e4(r0, r1, r2, r3);
    goto L08215bec;
L08215bf8:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
L08215bfa:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = r6;
    r0 = ext_08215924(r0, r1, r2, r3);
    goto L08215bec;
L08215c04:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08215bfa;
L08215c08:
    r1 = r5;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08215c28;
L08215c14:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    if (r3 != 0) goto L08215c28;
L08215c18:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000078u;
    r0 = ext_08215124(r0, r1, r2, r3);
L08215c28:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 840)) = (uint32_t)r3;
    r1 = 0x06078CFDu;
    r0 = 0x08339484u;
    r3 = r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L08215c38:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08215a72;
L08215c3c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = 0x06078D52u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 14));
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = 0x08339484u;
    *(volatile uint32_t *)((_frame + 844)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 844)) + 4) = r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 840)) = (uint32_t)r3;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    if (r3 != 0) goto L08215ca4;
L08215c66:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 6));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3));
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 5));
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r0 = 0x08339484u;
    r1 = sh_lsr(r1, 0x00000004u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r1 = (r1 >> 2) & 0x00000003u;
    *(volatile uint32_t *)((_frame + 848)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r1 = (r1 & 0x00000003u);
    *(volatile uint32_t *)((_frame + 844)) = (uint32_t)r1;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3));
    r1 = 0x06078DE1u;
    r2 = sh_lsr(r2, 0x00000004u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 840)) = (uint32_t)r2;
    r3 = (r3 & 0x0000000Fu);
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L08215c9a:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08215124(r0, r1, r2, r3);
    goto L08215bec;
L08215ca4:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08215c9a;
L08215ca8:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3));
    *(volatile uint32_t *)((_frame + 868)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7));
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 6));
    r0 = 0x08339484u;
    r1 = sh_lsr(r1, 0x00000007u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 6));
    r1 = (r1 & 0x0000007Fu);
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 5));
    r1 = sh_lsr(r1, 0x00000004u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 5));
    r1 = (r1 & 0x0000000Fu);
    *(volatile uint32_t *)((_frame + 848)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(volatile uint32_t *)((_frame + 844)) = (uint32_t)r1;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3));
    r1 = 0x06078E51u;
    r2 = (r2 & 0x00000001u);
    *(volatile uint32_t *)((_frame + 840)) = (uint32_t)r2;
    r3 = sh_lsr(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = 0x00000009u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08215c9a;
L08215ce8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000078u;
L08215cee:
    r0 = ext_08215254(r0, r1, r2, r3);
    goto L08215bec;
L08215cf4:
    r0 = r5;
    goto L08215cee;
L08215d24:
    r1 = r5;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    if (r0 == 0) goto L08215d38;
L08215d2e:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (0x0000004Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000004Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
L08215d38:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828dde0(r0, r1, r2, r3);
    goto L08215bec;
L08215d42:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 40));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 208));
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 916));
    r1 = r8;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 840) + 0x0000003Cu;
    *(volatile uint32_t *)((_frame + 944)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r10;
    *(volatile uint32_t *)((_frame + 952)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r8;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r1 = r4;
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000078u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000070u;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000044u;
    *(volatile uint32_t *)((_frame + 908)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 908)) + 4) = r4;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000044u;
    r0 = r1;
    r2 = r7;
    r0 = ext_082e6840(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 940));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 936));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 944));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 948));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000078u;
    r3 = *(volatile uint32_t *)((_frame + 956));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = ext_082e68e4(r0, r1, r2, r3);
    goto L08215ba8;
L08215da2:
    r0 = ext_082186b0(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_081fda92(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x06078F4Du;
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x1423315Du;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    }
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 840)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 840)) + 4) = r2;
    r0 = 0x08339484u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08215c38;
L08215dce:
    r0 = ext_082186b0(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08219020(r0, r1, r2, r3);
    goto L08215bec;
L08215de0:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = 0x06078FBAu;
    r0 = 0x08339484u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r4;
    r1 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000078u;
    *(volatile uint16_t *)((_frame + 964)) = (uint16_t)r4;
    r0 = ext_0821f954(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 960));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08215c38;
L08215e04:
    r3 = *(volatile uint16_t *)((_frame + 962));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08215c38;
L08215e0e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00008000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00008000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08215e1a;
L08215e16:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08215e22;
L08215e1a:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08215c38;
L08215e20:
    r1 = r4;
L08215e22:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r0 = ext_082152f0(r0, r1, r2, r3);
    goto L08215c38;
L08215e2a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 844)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 840)) = (uint32_t)r3;
    r2 = 0x0201u;
    r3 = r4;
    r1 = (uint32_t)(uintptr_t)(_frame + 840) + 0x0000004Cu;
    r0 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000060u;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r4;
    *(volatile uint16_t *)((_frame + 908)) = (uint16_t)r4;
    *(volatile uint16_t *)((_frame + 916)) = (uint16_t)r4;
    r0 = ext_08285194(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)((_frame + 916));
    r1 = 0x06079017u;
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 936));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08215c38;
L08215e62:
    r3 = *(volatile uint16_t *)((_frame + 916));
    r1 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000044u;
    r0 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000078u;
    r0 = ext_08285384(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 908));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08215ef2;
L08215e76:
    r2 = *(volatile uint32_t *)((_frame + 960));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1));
    r4 = (r4 | sh_lsl(r1, 8u));
L08215e80:
    r1 = 0x06079074u;
    r0 = 0x08339484u;
    *(volatile uint32_t *)((_frame + 840)) = (uint32_t)r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 844)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 840)) = (uint32_t)r3;
    r2 = 0x0202u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 840) + 0x0000004Cu;
    r0 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000060u;
    r0 = ext_08285194(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 936));
    r1 = 0x060790C9u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = 0x08339484u;
    r3 = ((r3 >> 8) & 0x00FF00FFu) | ((r3 << 8) & 0xFF00FF00u);
    r3 = r3 & 0xFFFFu;
    *(volatile uint32_t *)((_frame + 840)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)((_frame + 916));
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 916));
    r2 = *(volatile uint32_t *)((_frame + 936));
    r1 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000044u;
    r0 = (uint32_t)(uintptr_t)(_frame + 840) + 0x00000078u;
    r0 = ext_08285384(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 908));
    if (r3 == 0) goto L08215ef6;
L08215ece:
    r2 = *(volatile uint32_t *)((_frame + 960));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1));
    r7 = (r7 | sh_lsl(r1, 8u));
L08215ed8:
    r1 = 0x0607911Eu;
    r0 = 0x08339484u;
    *(volatile uint32_t *)((_frame + 840)) = (uint32_t)r7;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08215c38;
L08215eea:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08215c38;
L08215ef0:
    goto L08215e16;
L08215ef2:
    r4 = r3;
    goto L08215e80;
L08215ef6:
    r7 = r3;
    goto L08215ed8;
    return r0;
}
