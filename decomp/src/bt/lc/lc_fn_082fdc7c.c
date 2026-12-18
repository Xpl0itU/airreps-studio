/* S865 C-conversion proof (Task FA2, 2026-12-18): C-semantic promotion.
 * Ladder: std PASS, gen 148 compared zero failures, gen2 96
 * compared zero failures, bespoke 217 compared (217 HAND cases in
 * verify_ej.py _cases_082fdc7c plus the merged CQ/synth corpus)
 * zero failures; block coverage 374/374.
 * The function is a four-mode configuration handler (TBH on
 * entry r0 - 1): mode 1 walks a linked list (0x083063e4
 * next-node, 0x083064a6 name lookup, 0x08306388 typed parse),
 * mode 2 switches on the byte at [entry r2 + 1], mode 3 updates
 * a struct on entry r2 gated on entry r1, mode 4 is an
 * allocation path gated on the byte at [entry r2]; any other
 * entry r0 returns -2 after a log. The parse callee is modelled
 * per occurrence with register-relative writes forming the
 * frame slots its pointer arguments address; the lookup and
 * next-node callees are modelled per occurrence; the mode-3
 * 0x142470a4 state block, the mode-2 0x142472dc cell and the
 * mode-4 0x082357ec struct writes are poked / modelled per
 * case.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9428(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d96b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e4e00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08228c28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08228da4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08228ea0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082357e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082357e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082357ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08235900(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08235958(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f78dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f7d78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f80b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f87ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f8a64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f8f54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f91f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f9218(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f9308(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f933c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f9354(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f981c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fbbb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fbdc8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fbdf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fc18c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fc6d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fcc38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fcc70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fccc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fcd00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fcd38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fcd60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fcf70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fcfa8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fcfe0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd018(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd050(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd094(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd0c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd0fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd134(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd16c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd1a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd1dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd3ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd7b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd7cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd8ae(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd8c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd95c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd9ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fdab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fdaf0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fdc38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306388(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083063e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083064a6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309b80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e90(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t lc_fn_082fdc7c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082fdc7c;
L082fdc7c:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 836)) = (uint16_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 842)) = (uint16_t)r2;
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = r0;
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ff4e6;
L082fdc9a:
    switch (r2) {
    case 0: goto L082fdca6;
    case 1: goto L082fecdc;
    case 2: goto L082fe7de;
    case 3: goto L082ff200;
    default: return r0; }
L082fdca6:
    r1 = 0x0000005Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_083063e4(r0, r1, r2, r3);
    if (r0 != 0) goto L082fdcbc;
L082fdcb0:
    r4 = 0xFFFFFFFFu;
L082fdcb4:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L082fdcbc:
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r1 = 0x0833750Bu;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r6 = r0;
    if (r0 == 0) goto L082fdd1c;
L082fdcca:
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000002Cu;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000001Eu;
    r1 = 0x08337518u;
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000020u;
    r0 = r5;
    r0 = ext_08306388(r0, r1, r2, r3);
    r2 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fdcf2;
L082fdce2:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060973B2u;
    r0 = r2;
    r0 = ext_08235958(r0, r1, r2, r3);
    r4 = 0xFFFFFFFFu;
    goto L082fdcb4;
L082fdcf2:
    r3 = *(volatile uint16_t *)((_frame + 840));
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 852));
    r1 = 0x0609734Fu;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)((_frame + 838));
    r0 = ext_08235900(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 852));
    r1 = *(volatile uint8_t *)((_frame + 840));
    r0 = *(volatile uint8_t *)((_frame + 838));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082fcd60(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fdd1c:
    r1 = 0x08337510u;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082fdd74;
L082fdd28:
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000001Eu;
    r1 = 0x0833752Bu;
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000024u;
    r0 = r5;
    r0 = ext_08306388(r0, r1, r2, r3);
    r2 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fdd50;
L082fdd40:
    r1 = 0x0609730Cu;
    r2 = r6;
    r0 = r6;
    r0 = ext_08235958(r0, r1, r2, r3);
    r4 = 0xFFFFFFFFu;
    goto L082fdcb4;
L082fdd50:
    r3 = *(volatile uint32_t *)((_frame + 908));
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 844));
    r1 = 0x060972AEu;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r0 = r6;
    r3 = *(volatile uint16_t *)((_frame + 838));
    r0 = ext_08235900(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 908));
    r1 = *(volatile uint32_t *)((_frame + 844));
    r0 = *(volatile uint8_t *)((_frame + 838));
    r0 = ext_082fcd00(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fdd74:
    r1 = 0x0833753Eu;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r6 = r0;
    if (r0 == 0) goto L082fddb8;
L082fdd80:
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000001Eu;
    r1 = 0x0833754Bu;
    r0 = r5;
    r0 = ext_08306388(r0, r1, r2, r3);
    r2 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fdda2;
L082fdd92:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0609726Du;
    r0 = r2;
    r0 = ext_08235958(r0, r1, r2, r3);
    r4 = 0xFFFFFFFFu;
    goto L082fdcb4;
L082fdda2:
    r0 = r4;
    r3 = *(volatile uint16_t *)((_frame + 838));
    r1 = 0x06097230u;
    r0 = ext_08235900(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082fd3ac(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fddb8:
    r1 = 0x083129D7u;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082fddee;
L082fddc4:
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000001Eu;
    r1 = 0x0833754Bu;
    r0 = r5;
    r0 = ext_08306388(r0, r1, r2, r3);
    r2 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fdd92;
L082fddd6:
    r3 = *(volatile uint16_t *)((_frame + 838));
    r1 = 0x06097230u;
    r0 = r6;
    r0 = ext_08235900(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)((_frame + 838));
    r0 = ext_082fcd38(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fddee:
    r1 = 0x08337556u;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fe0b4;
L082fddfe:
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000022u;
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000024u;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000001Eu;
    r1 = 0x08337563u;
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    r0 = r5;
    r0 = ext_08306388(r0, r1, r2, r3);
    r2 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    { int64_t _d = (int64_t)(r2) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000004u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fde2c;
L082fde1c:
    r2 = r4;
    r0 = r4;
    r1 = 0x060971EBu;
    r0 = ext_08235958(r0, r1, r2, r3);
    r4 = 0xFFFFFFFFu;
    goto L082fdcb4;
L082fde2c:
    r3 = *(volatile uint16_t *)((_frame + 842));
    *(volatile uint32_t *)((_frame + 816)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 844));
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 908));
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r1 = 0x0609717Du;
    r3 = *(volatile uint16_t *)((_frame + 838));
    r0 = r4;
    r0 = ext_08235900(r0, r1, r2, r3);
    r6 = 0x00000006u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082fde4a:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r6 = (r6 & 0x000000FFu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fde88;
L082fde52:
    r3 = *(volatile uint16_t *)((_frame + 908));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fdeb4;
L082fde5a:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fdfec;
L082fde60:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fe7ce;
L082fde66:
    if (r5 == 0) goto L082fde78;
L082fde68:
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000020u;
    r1 = 0x08337552u;
    r0 = r5;
    r0 = ext_08306388(r0, r1, r2, r3);
    r2 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fde9e;
L082fde78:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0609713Cu;
    r0 = r2;
    r0 = ext_08235958(r0, r1, r2, r3);
    r4 = 0xFFFFFFFFu;
    goto L082fdcb4;
L082fde88:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fde4a;
L082fde8c:
    r0 = r5;
    r1 = 0x0000002Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083063e4(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fde4a;
L082fde9a:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L082fde4a;
L082fde9e:
    r3 = *(volatile uint8_t *)((_frame + 842));
    r2 = *(volatile uint8_t *)((_frame + 840));
    r1 = *(volatile uint32_t *)((_frame + 844));
    r0 = *(volatile uint8_t *)((_frame + 838));
    r0 = ext_082fccc0(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fdeb4:
    if (r5 == 0) goto L082fdec6;
L082fdeb6:
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000002Cu;
    r1 = 0x08337552u;
    r0 = r5;
    r0 = ext_08306388(r0, r1, r2, r3);
    r2 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fded6;
L082fdec6:
    r1 = 0x060970F4u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082fdeca:
    r0 = r2;
    r0 = ext_08235958(r0, r1, r2, r3);
L082fded0:
    r4 = 0xFFFFFFFFu;
    goto L082fdcb4;
L082fded6:
    r1 = 0x0000002Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_083063e4(r0, r1, r2, r3);
    if (r0 == 0) goto L082fdf24;
L082fdee0:
    r3 = *(volatile uint16_t *)((_frame + 852));
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fdf80;
L082fdeea:
    r7 = 0x14246FBDu;
    r9 = 0x0833757Au;
    r8 = r7 + 0x0000005Eu;
    r5 = r6;
L082fdef6:
    { int64_t _d = (int64_t)(r8) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r7)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fdf2a;
L082fdefa:
    r3 = 0x14246FBDu;
    r2 = *(volatile uint8_t *)((_frame + 842));
    r1 = *(volatile uint32_t *)((_frame + 844));
    r0 = *(volatile uint8_t *)((_frame + 838));
    r0 = ext_082fcc38(r0, r1, r2, r3);
    r4 = r0;
L082fdf0c:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fdcb4;
L082fdf12:
    r3 = *(volatile uint16_t *)((_frame + 852));
    r1 = 0x0609705Bu;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235958(r0, r1, r2, r3);
    goto L082fded0;
L082fdf24:
    r1 = 0x060970AAu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082fdeca;
L082fdf2a:
    if (r4 == 0) goto L082fdf4e;
L082fdf2c:
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000034u;
    r1 = r9;
    r0 = r4;
    r0 = ext_08306388(r0, r1, r2, r3);
    r6 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000034u;
    r0 = r7 + 0x0000005Eu;
    r6 = (uint32_t)((int32_t)(r6 << 24) >> 24);
    r0 = ext_08309de0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r5 = r5 + 0x00000001u;
    }
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082fdf4e:
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L082fdef6;
L082fdf52:
    if (r4 == 0) goto L082fdf76;
L082fdf54:
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000034u;
    r1 = r8;
    r0 = r4;
    r0 = ext_08306388(r0, r1, r2, r3);
    r7 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000034u;
    r0 = r9 + r6;
    r7 = (uint32_t)((int32_t)(r7 << 24) >> 24);
    r0 = ext_08309de0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r5 = r5 + 0x00000001u;
    }
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082fdf76:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
L082fdf78:
    { int64_t _d = (int64_t)(r6) - (0x0000005Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000005Eu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fdf52;
L082fdf7c:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082fdf0c;
L082fdf80:
    r8 = 0x0833757Au;
    r9 = 0x14246FBDu;
    r5 = r6;
    goto L082fdf78;
L082fdfec:
    if (r5 == 0) goto L082fdffe;
L082fdfee:
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000002Cu;
    r1 = 0x08337552u;
    r0 = r5;
    r0 = ext_08306388(r0, r1, r2, r3);
    r2 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fe00e;
L082fdffe:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x06097013u;
    r0 = r2;
    r0 = ext_08235958(r0, r1, r2, r3);
    r4 = 0xFFFFFFFFu;
    goto L082fdcb4;
L082fe00e:
    r1 = 0x0000002Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_083063e4(r0, r1, r2, r3);
    if (r0 == 0) goto L082fe05e;
L082fe018:
    r3 = *(volatile uint16_t *)((_frame + 852));
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fe0aa;
L082fe022:
    r7 = 0x14246FBDu;
    r8 = 0x0833757Au;
    r5 = r7 + 0x00000054u;
L082fe02c:
    { int64_t _d = (int64_t)(r5) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r7)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fe06e;
L082fe030:
    r3 = 0x14246FBDu;
    r2 = *(volatile uint8_t *)((_frame + 842));
    r1 = *(volatile uint32_t *)((_frame + 844));
    r0 = *(volatile uint8_t *)((_frame + 838));
    r0 = ext_082fcc38(r0, r1, r2, r3);
    r4 = r0;
L082fe042:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fdcb4;
L082fe048:
    r3 = *(volatile uint16_t *)((_frame + 852));
    r1 = 0x06096F7Au;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235958(r0, r1, r2, r3);
    r4 = 0xFFFFFFFFu;
    goto L082fdcb4;
L082fe05e:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x06096FC9u;
    r0 = r2;
    r0 = ext_08235958(r0, r1, r2, r3);
    r4 = 0xFFFFFFFFu;
    goto L082fdcb4;
L082fe06e:
    if (r4 == 0) goto L082fe086;
L082fe070:
    r0 = r4;
    r2 = r7 + 0x00000054u;
    r1 = r8;
    r0 = ext_08306388(r0, r1, r2, r3);
    r0 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r6 = r6 + 0x00000001u;
    }
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082fe086:
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L082fe02c;
L082fe08a:
    if (r4 == 0) goto L082fe0a0;
L082fe08c:
    r0 = r4;
    { uint64_t _s = (uint64_t)(r7) + (r5);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = r8;
    r0 = ext_08306388(r0, r1, r2, r3);
    r0 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r6 = r6 + 0x00000001u;
    }
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082fe0a0:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
L082fe0a2:
    { int64_t _d = (int64_t)(r5) - (0x00000054u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000054u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fe08a;
L082fe0a6:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082fe042;
L082fe0aa:
    r7 = 0x14246FBDu;
    r8 = 0x0833757Au;
    r5 = r6;
    goto L082fe0a2;
L082fe0b4:
    r1 = 0x0833757Eu;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fe23a;
L082fe0c4:
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000028u;
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000024u;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000001Eu;
    r1 = 0x08337587u;
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000001Cu;
    r0 = r5;
    r0 = ext_08306388(r0, r1, r2, r3);
    r2 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    { int64_t _d = (int64_t)(r2) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000004u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fe0f0;
L082fe0e0:
    r1 = 0x06096F39u;
    r2 = r6;
    r0 = r6;
    r0 = ext_08235958(r0, r1, r2, r3);
    r4 = 0xFFFFFFFFu;
    goto L082fdcb4;
L082fe0f0:
    r3 = *(volatile uint32_t *)((_frame + 848));
    *(volatile uint32_t *)((_frame + 816)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 844));
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 836));
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r1 = 0x06096ECEu;
    r3 = *(volatile uint16_t *)((_frame + 838));
    r0 = r6;
    r0 = ext_08235900(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 836));
    { int64_t _d = (int64_t)(r3) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082fe7ce;
L082fe114:
    switch (r3) {
    case 0: goto L082fe124;
    case 1: goto L082fe136;
    case 2: goto L082fe148;
    case 3: goto L082fe15a;
    case 4: goto L082fe1a8;
    case 5: goto L082fe1c8;
    case 6: goto L082fe1d8;
    case 7: goto L082fe1e8;
    case 8: goto L082fe1f8;
    case 9: goto L082fe208;
    case 10: goto L082fe218;
    case 11: goto L082fe228;
    default: return r0; }
L082fe124:
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)((_frame + 848)));
    r1 = *(volatile uint32_t *)((_frame + 844));
    r0 = *(volatile uint8_t *)((_frame + 838));
    r0 = ext_082fcf70(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fe136:
    r2 = *(volatile uint8_t *)((_frame + 848));
    r1 = *(volatile uint32_t *)((_frame + 844));
    r0 = *(volatile uint8_t *)((_frame + 838));
    r0 = ext_082fcfa8(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fe148:
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)((_frame + 848)));
    r1 = *(volatile uint32_t *)((_frame + 844));
    r0 = *(volatile uint8_t *)((_frame + 838));
    r0 = ext_082fcfe0(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fe15a:
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)((_frame + 848)));
    r1 = *(volatile uint32_t *)((_frame + 844));
    r0 = *(volatile uint8_t *)((_frame + 838));
    r0 = ext_082fd018(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fe16c:
    if (r5 == 0) goto L082fe17c;
L082fe16e:
    r0 = r5;
    r1 = 0x0000002Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083063e4(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L082fe17c;
L082fe17a:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
L082fe17c:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r4 = (r4 & 0x000000FFu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fe16c;
L082fe184:
    if (r5 == 0) goto L082fe198;
L082fe186:
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000002Cu;
    r1 = 0x08313CC8u;
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000034u;
    r0 = r5;
    r0 = ext_08306388(r0, r1, r2, r3);
    r2 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fe1ac;
L082fe198:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x06096E97u;
    r0 = r2;
    r0 = ext_08235958(r0, r1, r2, r3);
    r4 = 0xFFFFFFFFu;
    goto L082fdcb4;
L082fe1a8:
    r4 = 0x00000006u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082fe17c;
L082fe1ac:
    r3 = *(volatile uint8_t *)((_frame + 860));
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r2 = *(volatile uint8_t *)((_frame + 848));
    r3 = *(volatile uint8_t *)((_frame + 852));
    r1 = *(volatile uint32_t *)((_frame + 844));
    r0 = *(volatile uint8_t *)((_frame + 838));
    r0 = ext_082fd050(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fe1c8:
    r1 = *(volatile uint32_t *)((_frame + 844));
    r2 = *(volatile uint32_t *)((uint8_t *)((_frame + 844)) + 4);
    r0 = *(volatile uint8_t *)((_frame + 838));
    r0 = ext_082fd094(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fe1d8:
    r1 = *(volatile uint32_t *)((_frame + 844));
    r2 = *(volatile uint32_t *)((uint8_t *)((_frame + 844)) + 4);
    r0 = *(volatile uint8_t *)((_frame + 838));
    r0 = ext_082fd0c8(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fe1e8:
    r1 = *(volatile uint32_t *)((_frame + 844));
    r2 = *(volatile uint32_t *)((uint8_t *)((_frame + 844)) + 4);
    r0 = *(volatile uint8_t *)((_frame + 838));
    r0 = ext_082fd0fc(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fe1f8:
    r1 = *(volatile uint32_t *)((_frame + 844));
    r2 = *(volatile uint32_t *)((uint8_t *)((_frame + 844)) + 4);
    r0 = *(volatile uint8_t *)((_frame + 838));
    r0 = ext_082fd134(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fe208:
    r1 = *(volatile uint32_t *)((_frame + 844));
    r2 = *(volatile uint32_t *)((uint8_t *)((_frame + 844)) + 4);
    r0 = *(volatile uint8_t *)((_frame + 838));
    r0 = ext_082fd16c(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fe218:
    r1 = *(volatile uint32_t *)((_frame + 844));
    r2 = *(volatile uint32_t *)((uint8_t *)((_frame + 844)) + 4);
    r0 = *(volatile uint8_t *)((_frame + 838));
    r0 = ext_082fd1a4(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fe228:
    r2 = *(volatile uint8_t *)((_frame + 848));
    r1 = *(volatile uint32_t *)((_frame + 844));
    r0 = *(volatile uint8_t *)((_frame + 838));
    r0 = ext_082fd1dc(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fe23a:
    r1 = 0x0833759Eu;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fe380;
L082fe248:
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000002Cu;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r1 = 0x083375AFu;
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000034u;
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000001Eu;
    r0 = r5;
    r0 = ext_08306388(r0, r1, r2, r3);
    r0 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fe31a;
L082fe260:
    r1 = 0x06095A90u;
    r2 = r4;
    r0 = r4;
    r0 = ext_08235958(r0, r1, r2, r3);
L082fe26a:
    r4 = 0xFFFFFFFFu;
    goto L082fdcb4;
L082fe2ac:
    if (r5 == 0) goto L082fe2bc;
L082fe2ae:
    r0 = r5;
    r1 = 0x0000002Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083063e4(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L082fe2bc;
L082fe2ba:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
L082fe2bc:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r4 = (r4 & 0x000000FFu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fe2ac;
L082fe2c4:
    r3 = *(volatile uint16_t *)((_frame + 852));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fe374;
L082fe2cc:
    r7 = 0x14246FBDu;
    r9 = 0x0833757Au;
    r8 = r7 + 0x0000005Eu;
    r6 = r4;
L082fe2d8:
    { int64_t _d = (int64_t)(r7) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r8)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fe31e;
L082fe2dc:
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 838));
    r0 = *(volatile uint8_t *)((_frame + 860));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(0x00000000u) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r1)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r3) + (r1) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    r1 = 0x14246FBDu;
    *(volatile uint8_t *)((_frame + 921)) = (uint8_t)r3;
    r0 = ext_082fdaf0(r0, r1, r2, r3);
    r4 = r0;
L082fe302:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fdcb4;
L082fe308:
    r3 = *(volatile uint16_t *)((_frame + 852));
    r1 = 0x06095A3Du;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235958(r0, r1, r2, r3);
    goto L082fe26a;
L082fe31a:
    r4 = 0x00000005u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082fe2bc;
L082fe31e:
    if (r5 == 0) goto L082fe342;
L082fe320:
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000028u;
    r1 = r9;
    r0 = r5;
    r0 = ext_08306388(r0, r1, r2, r3);
    r4 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000028u;
    r0 = r7 + 0x0000005Eu;
    r4 = (uint32_t)((int32_t)(r4 << 24) >> 24);
    r0 = ext_08309de0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r6 = r6 + 0x00000001u;
    }
    { uint64_t _s = (uint64_t)(r5) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
L082fe342:
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L082fe2d8;
L082fe346:
    if (r5 == 0) goto L082fe36a;
L082fe348:
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000028u;
    r1 = r8;
    r0 = r5;
    r0 = ext_08306388(r0, r1, r2, r3);
    r7 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000028u;
    r0 = r9 + r4;
    r7 = (uint32_t)((int32_t)(r7 << 24) >> 24);
    r0 = ext_08309de0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r6 = r6 + 0x00000001u;
    }
    { uint64_t _s = (uint64_t)(r5) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
L082fe36a:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082fe36c:
    { int64_t _d = (int64_t)(r4) - (0x0000005Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000005Eu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fe346;
L082fe370:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082fe302;
L082fe374:
    r8 = 0x0833757Au;
    r9 = 0x14246FBDu;
    r6 = r4;
    goto L082fe36c;
L082fe380:
    r1 = 0x083375C2u;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    if (r0 == 0) goto L082fe3c4;
L082fe38a:
    r1 = 0x083375D3u;
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000028u;
    r0 = r5;
    r0 = ext_08306388(r0, r1, r2, r3);
    r0 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fe3aa;
L082fe39a:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x06095B18u;
    r0 = r2;
    r0 = ext_08235958(r0, r1, r2, r3);
    r4 = 0xFFFFFFFFu;
    goto L082fdcb4;
L082fe3aa:
    r3 = *(volatile uint32_t *)((_frame + 848));
    r1 = 0x06095AD9u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235900(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)((_frame + 848));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082fdab0(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fe3c4:
    r1 = 0x083375DEu;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    if (r0 == 0) goto L082fe40c;
L082fe3ce:
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000028u;
    r1 = 0x08313CC1u;
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000002Cu;
    r0 = r5;
    r0 = ext_08306388(r0, r1, r2, r3);
    r2 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fe3f0;
L082fe3e0:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060959F1u;
    r0 = r2;
    r0 = ext_08235958(r0, r1, r2, r3);
    r4 = 0xFFFFFFFFu;
    goto L082fdcb4;
L082fe3f0:
    r3 = *(volatile uint32_t *)((_frame + 852));
    r1 = 0x060959A6u;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 848));
    r0 = ext_08235900(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)((_frame + 852));
    r0 = *(volatile uint32_t *)((_frame + 848));
    r0 = ext_082fdc38(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fe40c:
    r1 = 0x083375F2u;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r6 = r0;
    if (r0 == 0) goto L082fe468;
L082fe418:
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000034u;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r1 = 0x08337604u;
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000002Cu;
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000028u;
    r0 = r5;
    r0 = ext_08306388(r0, r1, r2, r3);
    r0 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    { int64_t _d = (int64_t)(r0) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000004u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fe462;
L082fe432:
    r2 = *(volatile uint32_t *)((_frame + 848));
    r0 = *(volatile uint32_t *)((_frame + 852));
    r1 = *(volatile uint16_t *)((_frame + 908));
    r2 = sh_lsl(r2, 0x0000000Cu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = sh_lsl(r0, 0x00000008u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 & 0x000FF000u);
    r0 = r0 & 0xFFFFu;
    r0 = (r0 | r2);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)((_frame + 860));
    r2 = sh_lsl(r2, 0x00000004u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 & 0x00000FF0u);
    r2 = (r2 | r0);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 | 0x00005000u);
    r0 = 0x0D33u;
    r0 = ext_081d9428(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082fdcb4;
L082fe462:
    r4 = 0xFFFFFFFFu;
    goto L082fdcb4;
L082fe468:
    r1 = 0x0833761Bu;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082fe47e;
L082fe474:
    r3 = 0x142472D0u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r4 = r6;
    goto L082fdcb4;
L082fe47e:
    r1 = 0x0833762Au;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r6 = r0;
    if (r0 == 0) goto L082fe490;
L082fe48a:
    r0 = ext_08228c28(r0, r1, r2, r3);
    goto L082fdcb4;
L082fe490:
    r1 = 0x08337636u;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082fe4a4;
L082fe49c:
    r0 = ext_08228ea0(r0, r1, r2, r3);
    r4 = r6;
    goto L082fdcb4;
L082fe4a4:
    r1 = 0x08337643u;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r6 = r0;
    if (r0 == 0) goto L082fe4da;
L082fe4b0:
    r1 = 0x08313CC1u;
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r4;
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000028u;
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    r0 = r5;
    r0 = ext_08306388(r0, r1, r2, r3);
    r0 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fe4cc;
L082fe4c4:
    r4 = 0xFFFFFFFFu;
    goto L082fdcb4;
L082fe4cc:
    r1 = *(volatile uint32_t *)((_frame + 848));
    r0 = *(volatile uint8_t *)((_frame + 908));
    r0 = ext_08228da4(r0, r1, r2, r3);
    goto L082fdcb4;
L082fe4da:
    r1 = 0x08337652u;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fe5c4;
L082fe4e8:
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000028u;
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000002Cu;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r1 = 0x08337587u;
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000020u;
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000001Eu;
    r0 = r5;
    r0 = ext_08306388(r0, r1, r2, r3);
    r0 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    { int64_t _d = (int64_t)(r0) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000004u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fdce2;
L082fe506:
    r3 = *(volatile uint16_t *)((_frame + 840));
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 852));
    r1 = 0x0609734Fu;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)((_frame + 838));
    r0 = r6;
    r0 = ext_08235900(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 852));
    r1 = sh_lsr(r2, 0x00000011u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = sh_lsl(r1, 0x00000011u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = sh_lsr(r2, 0x00000010u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r1) - (0x00020000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00020000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 << (0x00000010u & 0xFFu);
    if (fZ) goto L082fe536;
L082fe530:
    { int64_t _d = (int64_t)(r3) - (0x00040000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00040000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fe55a;
L082fe536:
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 848));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)((_frame + 852));
    r1 = *(volatile uint8_t *)((_frame + 840));
    r0 = *(volatile uint8_t *)((_frame + 838));
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    r0 = ext_082fcd60(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fe55a:
    r1 = *(volatile uint8_t *)((_frame + 840));
    r0 = *(volatile uint8_t *)((_frame + 838));
    r3 = r6;
    r0 = ext_082fcd60(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fe5c4:
    r1 = 0x0833765Fu;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fe65c;
L082fe5d2:
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    *(volatile uint32_t *)((_frame + 820)) = (uint32_t)r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000024u;
    *(volatile uint32_t *)((_frame + 816)) = (uint32_t)r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000020u;
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000034u;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r1 = 0x08337671u;
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000002Cu;
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000028u;
    r0 = r5;
    r0 = ext_08306388(r0, r1, r2, r3);
    r0 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    { int64_t _d = (int64_t)(r0) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000006u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fe5fc;
L082fe5f4:
    r4 = 0xFFFFFFFFu;
    goto L082fdcb4;
L082fe5fc:
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309b80(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L082fe654;
L082fe606:
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0)) = (uint16_t)r4;
    r3 = *(volatile uint32_t *)((_frame + 848));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 852));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 3)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 860));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)((_frame + 840));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 5)) = (uint8_t)r2;
    r1 = *(volatile uint8_t *)((_frame + 844));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 6)) = (uint8_t)r1;
    r0 = *(volatile uint8_t *)((_frame + 908));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7)) = (uint8_t)r0;
    *(volatile uint32_t *)((_frame + 812)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 812)) + 4) = r0;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r2;
    r0 = 0x08337693u;
    r1 = *(volatile uint32_t *)((_frame + 848));
    r2 = *(volatile uint32_t *)((uint8_t *)((_frame + 848)) + 4);
    r0 = ext_081e4e00(r0, r1, r2, r3);
    r3 = r4;
    r2 = r5;
    r1 = 0x0000E000u;
    r0 = 0x0D33u;
    r0 = ext_081d9428(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08309e30(r0, r1, r2, r3);
    r4 = r7;
    goto L082fdcb4;
L082fe654:
    r4 = ~0x00000001u;
    goto L082fdcb4;
L082fe65c:
    r1 = 0x083376CCu;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r6 = r0;
    if (r0 == 0) goto L082fe69a;
L082fe668:
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000068u;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r1 = 0x0833752Bu;
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000006Cu;
    r0 = r5;
    r0 = ext_08306388(r0, r1, r2, r3);
    r0 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fe690;
L082fe688:
    r4 = 0xFFFFFFFFu;
    goto L082fdcb4;
L082fe690:
    r0 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    r0 = ext_082f9354(r0, r1, r2, r3);
    goto L082fdcb4;
L082fe69a:
    r1 = 0x08311854u;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    if (r0 == 0) goto L082fe6b0;
L082fe6a4:
    r0 = r6;
    r0 = ext_082f80b8(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fe6b0:
    r1 = 0x083376DFu;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    if (r0 == 0) goto L082fe6ea;
L082fe6ba:
    r1 = 0x08313CC1u;
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000002Cu;
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000028u;
    r0 = r5;
    r0 = ext_08306388(r0, r1, r2, r3);
    r0 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fdcb0;
L082fe6ce:
    r1 = *(volatile uint8_t *)((_frame + 852));
    r2 = *(volatile uint32_t *)((_frame + 848));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = sh_lsl(r2, 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = (r1 | 0x0000F000u);
    r0 = 0x0D33u;
    r0 = ext_081d9428(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082fdcb4;
L082fe6ea:
    r1 = 0x083376EDu;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r6 = r0;
    if (r0 == 0) goto L082fe724;
L082fe6f6:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r3;
    r1 = 0x08313CC1u;
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000028u;
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    r0 = r5;
    r0 = ext_08306388(r0, r1, r2, r3);
    r0 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fe714;
L082fe70c:
    r4 = 0xFFFFFFFFu;
    goto L082fdcb4;
L082fe714:
    r1 = *(volatile uint32_t *)((_frame + 908));
    r0 = (uint32_t)(int32_t)(*(volatile int16_t *)((_frame + 848)));
    r0 = ext_082fd8ae(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fe724:
    r1 = 0x083376FEu;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r7 = r0;
    if (r0 == 0) goto L082fe76a;
L082fe730:
    r1 = 0x08313CC1u;
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000002Cu;
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000028u;
    r0 = r5;
    r0 = ext_08306388(r0, r1, r2, r3);
    r0 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fe74a;
L082fe742:
    r4 = 0xFFFFFFFFu;
    goto L082fdcb4;
L082fe74a:
    r3 = *(volatile uint32_t *)((_frame + 848));
    *(volatile uint16_t *)((_frame + 910)) = (uint16_t)r3;
    r2 = r6;
    r3 = *(volatile uint32_t *)((_frame + 852));
    *(volatile uint16_t *)((_frame + 908)) = (uint16_t)r6;
    r1 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 912)) = (uint16_t)r3;
    r0 = ext_082fd8c8(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fe76a:
    r1 = 0x0833770Eu;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    if (r0 == 0) goto L082fe7d6;
L082fe774:
    r0 = 0x00000010u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309830(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fdcb4;
L082fe782:
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000034u;
    r1 = 0x08313CC1u;
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    r0 = r5;
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08306388(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r5;
    r2 = *(volatile uint32_t *)((_frame + 860));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r2;
    r1 = *(volatile uint32_t *)((_frame + 908));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r1;
    r0 = 0x0833771Fu;
    r0 = ext_081e4e00(r0, r1, r2, r3);
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000010u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_081d96b0(r0, r1, r2, r3);
    r3 = r5;
    r2 = r0;
    r1 = 0xB00Au;
    r0 = 0x0D33u;
    r0 = ext_081d9428(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08309e90(r0, r1, r2, r3);
    r4 = r7;
    goto L082fdcb4;
L082fe7ce:
    r4 = ~0x00000001u;
    goto L082fdcb4;
L082fe7d6:
    r4 = ~0x00000001u;
    goto L082fdcb4;
L082fe7de:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fe904;
L082fe7e4:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    r5 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r6 + 12)) + 4);
    if (!fZ) goto L082fe818;
L082fe7f0:
    *(volatile uint32_t *)((_frame + 812)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 812)) + 4) = r5;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r0;
    r1 = 0x06096E22u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235900(r0, r1, r2, r3);
    r3 = r6 + 0x00000024u;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r6 + 12)) + 4);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082f981c(r0, r1, r2, r3);
    r4 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    goto L082fdcb4;
L082fe818:
    r4 = 0x142470A4u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    if (r2 == 0) goto L082fe836;
L082fe81e:
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 144));
    { int64_t _d = (int64_t)(r12) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x0000000Bu)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fe836;
L082fe828:
    r7 = 0x14247324u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 148));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r2;
    r7 = 0x14247320u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r12;
L082fe836:
    *(volatile uint32_t *)((_frame + 828)) = (uint32_t)r3;
    r0 = ext_082fbdc8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 828));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r0;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 812)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 812)) + 4) = r5;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r0;
    r1 = 0x06096DB9u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235900(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 48));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fe886;
L082fe858:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 156));
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 148));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 148)) + 4);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 144));
    r0 = 0x0833775Cu;
    { uint64_t _s = (uint64_t)(r6) + (0x00000024u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000024u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r0 = ext_081e4e00(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r6;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 152));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 152)) + 4);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 148));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 144));
    r0 = ext_082f981c(r0, r1, r2, r3);
    r4 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    goto L082fdcb4;
L082fe886:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fe894;
L082fe88c:
    r4 = 0xFFFFFFFFu;
    goto L082fdcb4;
L082fe894:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r3 = r6 + 0x00000048u;
    r2 = r6 + 0x0000000Cu;
    r0 = ext_082f8f54(r0, r1, r2, r3);
    r3 = r6 + 0x00000024u;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r6 + 12)) + 4);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r0 = ext_082f981c(r0, r1, r2, r3);
    r4 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    goto L082fdcb4;
L082fe904:
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fe986;
L082fe908:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x06096D8Fu;
    r0 = r2;
    r0 = ext_08235900(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 48));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 + 0x00000024u;
    if (!fZ) goto L082fe930;
L082fe91e:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082fbbb0(r0, r1, r2, r3);
    r4 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    r0 = 0x08337791u;
    r0 = ext_081e4e00(r0, r1, r2, r3);
    goto L082fdcb4;
L082fe930:
    r4 = 0x142470A4u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 539));
    if (r0 == 0) goto L082fe97c;
L082fe938:
    *(volatile uint32_t *)((_frame + 828)) = (uint32_t)r1;
    r0 = ext_082f91f0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 144));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 148));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r3;
    r0 = ext_082f9218(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 539));
    r1 = *(volatile uint32_t *)((_frame + 828));
    if (r3 == 0) goto L082fe968;
L082fe956:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 540));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fe968;
L082fe95e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000080u;
    }
    if (!fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12)) = (uint32_t)r3;
    }
L082fe968:
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r6 + 12)) + 4);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r0 = ext_082f981c(r0, r1, r2, r3);
    r4 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    goto L082fdcb4;
L082fe97c:
    r0 = ext_082fbbb0(r0, r1, r2, r3);
    r4 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    goto L082fdcb4;
L082fe986:
    { int64_t _d = (int64_t)(r1) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000004u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fe9b4;
L082fe98a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 9));
    *(volatile uint32_t *)((_frame + 816)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r2 = r1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r1 = 0x06096D25u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235900(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 24));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 9));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r0 = ext_082f8a64(r0, r1, r2, r3);
    r4 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    goto L082fdcb4;
L082fe9b4:
    { int64_t _d = (int64_t)(r1) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000008u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fe9c8;
L082fe9b8:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 20));
    { uint64_t _s = (uint64_t)(r6) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = ext_082fc18c(r0, r1, r2, r3);
    r4 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    goto L082fdcb4;
L082fe9c8:
    { int64_t _d = (int64_t)(r1) - (0x00002000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00002000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fe9f4;
L082fe9ce:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 80));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fe9e2;
L082fe9d6:
    r0 = r1;
    r0 = ext_082f87ec(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fe9e2:
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ff4f8;
L082fe9e8:
    r0 = r1;
    r0 = ext_082f87ec(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fe9f4:
    { int64_t _d = (int64_t)(r1) - (0x00000200u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000200u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ff500;
L082fe9fc:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 28));
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082febb4;
L082fea04:
    r5 = 0x142470A4u;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 539));
    r8 = r5;
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fdcb4;
L082fea12:
    r2 = 0x00000054u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 29));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082feb1c;
L082fea22:
    r3 = r7;
    *(volatile uint32_t *)((_frame + 808)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 808)) + 4) = r7;
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000034u;
    r1 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000002Cu;
    r0 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000028u;
    r0 = ext_082fbdf4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 848));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r6 + 0x00000024u;
    if (!fZ) goto L082feab8;
L082fea3e:
    r3 = *(volatile uint8_t *)((_frame + 852));
    { int64_t _d = (int64_t)(r3) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082feab8;
L082fea46:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 29));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 540)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 860));
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0xFFFFDCD8u;
    *(volatile uint8_t *)((_frame + 937)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56));
    *(volatile uint8_t *)((_frame + 908)) = (uint8_t)r4;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r3 = r2;
    }
    r1 = 0x0000003Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000068u;
    r0 = 0x00000010u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r1;
    *(volatile uint16_t *)((_frame + 938)) = (uint16_t)r3;
    *(volatile uint16_t *)((_frame + 928)) = (uint16_t)r0;
    r0 = ext_082fc18c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 852));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint8_t)r3;
    r0 = r6;
    r3 = *(volatile uint32_t *)((_frame + 860));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 52)) = (uint8_t)r4;
    r1 = r5;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r0 + 4));
    *(volatile uint32_t *)(((uint8_t *)_ea)) = (uint32_t)r3;
    r0 = (uint32_t)_ea;
    r0 = ext_082fbbb0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x142466D8u;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = 0x000001F4u;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309850(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r4)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r4 = 0xFFFFFFFFu;
    }
L082feaaa:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x06095DC6u;
    r0 = r2;
    r0 = ext_08235900(r0, r1, r2, r3);
    goto L082fdcb4;
L082feab8:
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 539)) = (uint8_t)r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 29));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 540)) = (uint8_t)r3;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r3;
    r3 = 0x0000000Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint8_t)r3;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56));
    *(volatile uint8_t *)((_frame + 937)) = (uint8_t)r3;
    r3 = 0xFFFFDCD8u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 52)) = (uint8_t)r4;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r2 = r3;
    }
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000003Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000010u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 938)) = (uint16_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 16)) = (uint32_t)r7;
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000068u;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r1;
    *(volatile uint16_t *)((_frame + 928)) = (uint16_t)r0;
    r0 = ext_082fc18c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r3 = r7;
    r2 = r6 + 0x0000000Cu;
    r0 = ext_082f8f54(r0, r1, r2, r3);
    r3 = 0x142466DCu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r5;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r6 + 12)) + 4);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r0 = ext_082f981c(r0, r1, r2, r3);
    r4 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    goto L082feaaa;
L082feb1c:
    r0 = ext_082f91f0(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 539)) = (uint8_t)r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 29));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 540)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 144));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 148));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r3;
    r3 = 0x0000000Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 60)) = (uint8_t)r3;
    r0 = ext_082f9218(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r3 = r7;
    r2 = r6 + 0x0000000Cu;
    r0 = ext_082f8f54(r0, r1, r2, r3);
    r3 = 0x0501u;
    r2 = 0xFFFFDCD8u;
    *(volatile uint16_t *)((_frame + 860)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56));
    *(volatile uint16_t *)((_frame + 864)) = (uint16_t)r7;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r3 = r2;
    }
    r0 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000034u;
    *(volatile uint16_t *)((_frame + 862)) = (uint16_t)r3;
    r0 = ext_082f78dc(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082feb7c;
L082feb74:
    r4 = 0xFFFFFFFFu;
    goto L082fdcb4;
L082feb7c:
    r3 = r6 + 0x00000024u;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r6 + 12)) + 4);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r0 = ext_082f981c(r0, r1, r2, r3);
    r4 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    goto L082fdcb4;
L082febb4:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ff508;
L082febba:
    r7 = 0x142470A4u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 539));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ff510;
L082febc6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 540));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fec7c;
L082febce:
    r3 = 0x14247320u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 539)) = (uint8_t)r4;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fec6c;
L082febda:
    r3 = 0x142466DCu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fec66;
L082febe2:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 52)) = (uint8_t)r3;
    r3 = 0x14247324u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint8_t)r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r3;
    r1 = r6 + 0x00000024u;
    { uint64_t _s = (uint64_t)(r6) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082fbbb0(r0, r1, r2, r3);
    r6 = (uint32_t)((int32_t)(r0 << 24) >> 24);
L082febfa:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x142466D8u;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r5;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r5;
    r2 = 0x000001F4u;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309850(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fec78;
L082fec12:
    r1 = 0x06095CDEu;
    r2 = r5;
    r0 = r5;
    r0 = ext_08235958(r0, r1, r2, r3);
L082fec1c:
    r2 = 0x00000054u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 908)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 148));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 152));
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000068u;
    r0 = 0x00000010u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r1;
    *(volatile uint16_t *)((_frame + 928)) = (uint16_t)r0;
    *(volatile uint8_t *)((_frame + 937)) = (uint8_t)r3;
    *(volatile uint16_t *)((_frame + 938)) = (uint16_t)r5;
    *(volatile uint16_t *)((_frame + 940)) = (uint16_t)r5;
    r0 = ext_082fc18c(r0, r1, r2, r3);
    r0 = (r0 | r6);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    r1 = 0x06095D7Au;
    r2 = r5;
    r0 = r5;
    r0 = ext_08235900(r0, r1, r2, r3);
    goto L082fdcb4;
L082fec66:
    r6 = ~0x00000001u;
    goto L082febfa;
L082fec6c:
    r1 = r6 + 0x00000024u;
    r0 = ext_082fbbb0(r0, r1, r2, r3);
    r6 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    goto L082fec1c;
L082fec78:
    r6 = r5;
    goto L082fec1c;
L082fec7c:
    r0 = ext_082f91f0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 144));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 539)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 148));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r3;
    r3 = 0x0000000Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 60)) = (uint8_t)r3;
    r0 = ext_082f9218(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r6 + 0x0000000Cu;
    r0 = ext_082f8f54(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fe88c;
L082fecb0:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 152));
    { int64_t _d = (int64_t)(r2) - (0x00000080u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000080u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r6 + 0x00000024u;
    if (fZ) goto L082fecce;
L082fecbc:
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r6 + 12)) + 4);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r0 = ext_082f981c(r0, r1, r2, r3);
    r4 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    goto L082fdcb4;
L082fecce:
    r1 = r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082fbbb0(r0, r1, r2, r3);
    r4 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    goto L082fdcb4;
L082fecdc:
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000034u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x0000000Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 884)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082fed30;
L082fecf2:
    { int64_t _d = (int64_t)(r3) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000009u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082fed42;
L082fecf6:
    r2 = r3 - 0x0000000Au;
    { int64_t _d = (int64_t)(r2) - (0x00000016u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000016u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082fed42;
L082fecfe:
    switch (r2) {
    case 0: goto L082fed6c;
    case 1: goto L082fef62;
    case 2: goto L082fefe0;
    case 3: goto L082ff01e;
    case 4: goto L082ff02a;
    case 5: goto L082ff04c;
    case 6: goto L082fed54;
    case 7: goto L082fed60;
    case 8: goto L082fed42;
    case 9: goto L082fed42;
    case 10: goto L082fed42;
    case 11: goto L082fed42;
    case 12: goto L082fed42;
    case 13: goto L082fef9e;
    case 14: goto L082ff0aa;
    case 15: goto L082ff0e0;
    case 16: goto L082fed42;
    case 17: goto L082fefbc;
    case 18: goto L082fed42;
    case 19: goto L082fed42;
    case 20: goto L082fed42;
    case 21: goto L082fed42;
    case 22: goto L082ff148;
    default: return r0; }
L082fed30:
    { int64_t _d = (int64_t)(r3) - (0x0000009Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000009Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ff1da;
L082fed36:
    { int64_t _d = (int64_t)(r3) - (0x0000009Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000009Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ff1ce;
L082fed3c:
    { int64_t _d = (int64_t)(r3) - (0x0000009Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000009Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ff1aa;
L082fed42:
    r1 = 0x06096B96u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235958(r0, r1, r2, r3);
    r4 = ~0x00000001u;
    goto L082fdcb4;
L082fed54:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082f80b8(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fed60:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082f80b8(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fed6c:
    r4 = 0x142472DCu;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint16_t *)((_frame + 840)) = (uint16_t)r0;
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    if (!fZ) goto L082fed96;
L082fed7c:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r0;
    r0 = ext_082fbdc8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000003u;
    }
    if (!fZ) {
        r3 = 0x00000001u;
    }
L082fed90:
    *(volatile uint16_t *)((_frame + 838)) = (uint16_t)r3;
    goto L082fedb4;
L082fed96:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fee24;
L082fed9a:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r0;
    r0 = ext_082fbdc8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r1) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000009u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r0;
    *(volatile uint16_t *)((_frame + 838)) = (uint16_t)r3;
    if ((fC && !fZ)) goto L082fedb4;
L082fedb0:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r3;
L082fedb4:
    r2 = 0x14247309u;
    r3 = *(volatile uint16_t *)((_frame + 840));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r2 = *(volatile uint16_t *)((_frame + 838));
    *(volatile uint32_t *)((_frame + 820)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 852));
    r1 = 0x06096CAFu;
    *(volatile uint32_t *)((_frame + 812)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 812)) + 4) = r2;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235900(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 852));
    r1 = *(volatile uint8_t *)((_frame + 840));
    r0 = *(volatile uint8_t *)((_frame + 838));
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000034u;
    r0 = ext_082fcd60(r0, r1, r2, r3);
    r3 = 0x14208D24u;
    r2 = *(volatile uint32_t *)((_frame + 852));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r4 = r0;
    goto L082fdcb4;
L082fee24:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082fef5a;
L082fee2a:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = 0x00000003u;
    }
    if (!fZ) {
        r1 = 0x00000001u;
    }
    *(volatile uint16_t *)((_frame + 838)) = (uint16_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 6));
    *(volatile uint32_t *)((_frame + 808)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 808)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 816)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 816)) + 4) = r1;
    r3 = 0x00000384u;
    r1 = 0x06096CAFu;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235900(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 6));
    *(volatile uint32_t *)((_frame + 820)) = (uint32_t)r3;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 9));
    *(volatile uint32_t *)((_frame + 816)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 7));
    r1 = 0x06096CAFu;
    *(volatile uint32_t *)((_frame + 808)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 808)) + 4) = r2;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000384u;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235900(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 6));
    { int64_t _d = (int64_t)(r3) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082feee0;
L082fee7a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 7));
    r1 = 0x14208D1Du;
    r3 = r3 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 9));
    r6 = 0x14208D1Eu;
    r2 = sh_lsr(r3, 0x00000008u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r2 + sh_lsl(r2, 2u);
    r2 = r2 + sh_lsl(r2, 2u);
    r0 = sh_lsl(r2, 0x00000002u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (r2 == 0) goto L082fee9a;
L082fee98:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6)) = (uint16_t)r0;
L082fee9a:
    r3 = r3 & 0xFFu;
    r3 = r3 + sh_lsl(r3, 2u);
    r3 = r3 + sh_lsl(r3, 2u);
    r5 = 0x14208D20u;
    r2 = sh_lsl(r3, 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (r3 == 0) goto L082feeac;
L082feeaa:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5)) = (uint16_t)r2;
L082feeac:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = r2 & 0xFFFFu;
    r1 = r1 & 0xFFFFu;
    *(volatile uint32_t *)((_frame + 816)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 816)) + 4) = r1;
    r3 = r3 & 0xFFu;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 808)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 808)) + 4) = r3;
    *(volatile uint8_t *)((_frame + 885)) = (uint8_t)r3;
    *(volatile uint8_t *)((_frame + 884)) = (uint8_t)r0;
    *(volatile uint16_t *)((_frame + 886)) = (uint16_t)r2;
    *(volatile uint16_t *)((_frame + 888)) = (uint16_t)r1;
    r3 = 0x00000063u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082feed4:
    r1 = 0x06096CAFu;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235900(r0, r1, r2, r3);
    goto L082fedb4;
L082feee0:
    { int64_t _d = (int64_t)(r3) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint16_t *)((_frame + 888));
    if (!fZ) goto L082fef3e;
L082feee8:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 7));
    r3 = 0x14208D23u;
    r5 = 0x142466B4u;
    r2 = r2 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082feefc;
L082feef6:
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082feef8:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    goto L082fef10;
L082feefc:
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fef04;
L082fef00:
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082feef8;
L082fef04:
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fef34;
L082fef08:
    r2 = 0x00000009u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r2;
L082fef10:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = r3 & 0xFFu;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 & 0xFFu;
    *(volatile uint32_t *)((_frame + 808)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 808)) + 4) = r3;
    *(volatile uint8_t *)((_frame + 885)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 816)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 816)) + 4) = r1;
    *(volatile uint8_t *)((_frame + 884)) = (uint8_t)r0;
    *(volatile uint16_t *)((_frame + 886)) = (uint16_t)r2;
    r3 = 0x03E7u;
    goto L082feed4;
L082fef34:
    { int64_t _d = (int64_t)(r2) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000004u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x00000008u;
    }
    if (!fZ) {
        r2 = 0x00000009u;
    }
    goto L082feef8;
L082fef3e:
    r2 = *(volatile uint16_t *)((_frame + 886));
    *(volatile uint32_t *)((_frame + 816)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)((_frame + 885));
    *(volatile uint32_t *)((_frame + 820)) = (uint32_t)r1;
    r3 = 0x0000000Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 808)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 808)) + 4) = r2;
    *(volatile uint8_t *)((_frame + 884)) = (uint8_t)r3;
    r3 = 0x038Du;
    goto L082feed4;
L082fef5a:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r3;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082fed90;
L082fef62:
    r3 = 0x142472DCu;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fef9a;
L082fef6a:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x00000003u;
    }
    if (!fZ) {
        r2 = 0x00000001u;
    }
L082fef74:
    *(volatile uint16_t *)((_frame + 838)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)((_frame + 838));
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x06096C51u;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r2;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235900(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)((_frame + 838));
    r0 = ext_082fcd38(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fef9a:
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082fef74;
L082fef9e:
    r3 = 0x142472DCu;
    r0 = 0x14246FBDu;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    { uint64_t _s = (uint64_t)(r6) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = 0x14246FBDu;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082fcc70(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fefbc:
    r3 = 0x142472DCu;
    r0 = 0x14246FBDu;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    { uint64_t _s = (uint64_t)(r6) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    r1 = 0x14246FBDu;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    *(volatile uint8_t *)((_frame + 884)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000034u;
    r0 = ext_082fdaf0(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082fefe0:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)((_frame + 908)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)((_frame + 910)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 7));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 6));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)((_frame + 912)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 9));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)((_frame + 914)) = (uint16_t)r3;
    r0 = *(volatile uint32_t *)((_frame + 908));
    r1 = *(volatile uint32_t *)((uint8_t *)((_frame + 908)) + 4);
    r0 = ext_082fd7cc(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082ff01e:
    { uint64_t _s = (uint64_t)(r6) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082fd7b2(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082ff02a:
    r4 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000002Cu;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r6) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r4;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 4);
    r3 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 4) = r1;
    r0 = r3;
    r0 = ext_082f7d78(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082fdcb4;
L082ff04c:
    r3 = 0x142472DCu;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ff0a6;
L082ff054:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x00000003u;
    }
    if (!fZ) {
        r2 = 0x00000001u;
    }
L082ff05e:
    *(volatile uint16_t *)((_frame + 838)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)((_frame + 838));
    *(volatile uint32_t *)((_frame + 816)) = (uint32_t)r2;
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r6 + 2)));
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r2;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r2;
    r1 = 0x06096BCDu;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235900(r0, r1, r2, r3);
    r3 = 0x14208D24u;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = ~0x80000000u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ff096;
L082ff088:
    r0 = ext_082f91f0(r0, r1, r2, r3);
    r3 = 0x142470A4u;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 148));
    r0 = ext_082f9218(r0, r1, r2, r3);
L082ff096:
    r1 = r4;
    r0 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r6 + 2)));
    r0 = ext_082fd8ae(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082ff0a6:
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ff05e;
L082ff0aa:
    r4 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    *(volatile uint8_t *)((_frame + 910)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 6));
    *(volatile uint8_t *)((_frame + 911)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 7));
    *(volatile uint8_t *)((_frame + 912)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0);
    r3 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 4);
    r1 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r6 + 3)));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    r0 = ext_082fd95c(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082ff0e0:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)((_frame + 908)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    *(volatile uint8_t *)((_frame + 910)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 6));
    *(volatile uint8_t *)((_frame + 911)) = (uint8_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 7));
    *(volatile uint8_t *)((_frame + 912)) = (uint8_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    r0 = ext_082fc6d0(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082ff148:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ff1e2;
L082ff14e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ff1ea;
L082ff154:
    r3 = 0x142470A4u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ff1f2;
L082ff15c:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    if (r4 == 0) goto L082ff18e;
L082ff162:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ff178;
L082ff166:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    if (r3 == 0) goto L082ff16e;
L082ff16a:
    r3 = 0x142466E0u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
L082ff16e:
    r2 = 0xC901004Cu;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    goto L082fdcb4;
L082ff178:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ff1fa;
L082ff17c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    if (r3 == 0) goto L082ff184;
L082ff180:
    r3 = 0x142466E0u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
L082ff184:
    r2 = 0xC9010050u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    goto L082fdcb4;
L082ff18e:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    if (!fZ) goto L082ff19c;
L082ff194:
    r3 = 0xC901004Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    goto L082fdcb4;
L082ff19c:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082fdcb4;
L082ff1a2:
    r3 = 0xC9010050u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    goto L082fdcb4;
L082ff1aa:
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 952)) = (uint8_t)r3;
    r3 = 0x14247309u;
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = 0x00050000u;
    r0 = ext_082fd214(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082ff1ce:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082fd9ac(r0, r1, r2, r3);
    r4 = r0;
    goto L082fdcb4;
L082ff1da:
    r4 = ~0x00000001u;
    goto L082fdcb4;
L082ff1e2:
    r4 = ~0x00000001u;
    goto L082fdcb4;
L082ff1ea:
    r4 = ~0x00000001u;
    goto L082fdcb4;
L082ff1f2:
    r4 = ~0x00000001u;
    goto L082fdcb4;
L082ff1fa:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082fdcb4;
L082ff200:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ff20e;
L082ff206:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ff216;
L082ff20a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    if (r3 != 0) goto L082ff216;
L082ff20e:
    r4 = 0xFFFFFFFFu;
    goto L082fdcb4;
L082ff216:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000234u;
    r4 = 0x000000C2u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 844)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 844)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r4;
    r0 = ext_08309830(r0, r1, r2, r3);
    r8 = r0;
    r0 = r4;
    r0 = ext_08309830(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x00000010u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309830(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ff4b6;
L082ff246:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ff312;
L082ff24a:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ff312;
L082ff24e:
    r1 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000028u;
    r0 = 0xE304u;
    r0 = ext_082357ec(r0, r1, r2, r3);
    if (r0 == 0) goto L082ff278;
L082ff25a:
    r4 = 0xFFFFFFFFu;
L082ff25e:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ff4ba;
L082ff266:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2;
    r1 = 0x060954D6u;
    r0 = ext_08235900(r0, r1, r2, r3);
    r0 = r8;
    r0 = ext_08309e90(r0, r1, r2, r3);
    goto L082ff4ba;
L082ff278:
    r3 = *(volatile uint32_t *)((_frame + 848));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ff25a;
L082ff27e:
    r2 = *(volatile uint32_t *)((_frame + 860));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ff25a;
L082ff284:
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000034u;
    r1 = r5;
    r0 = 0xE304u;
    r0 = ext_082357e4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ff25a;
L082ff294:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 189));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082ff2a8;
L082ff29e:
    r1 = 0x06095492u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235958(r0, r1, r2, r3);
    goto L082ff25a;
L082ff2a8:
    r1 = 0x06095574u;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r0;
    r3 = 0xE304u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235900(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 189));
    r2 = 0x0832650Eu;
    r1 = 0x00000042u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r3) + (0x00000054u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000054u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r1 * r3 + r2;
    r1 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000024u;
    r9 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r0 = r9;
    r0 = ext_082357ec(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ff25a;
L082ff2d4:
    r3 = *(volatile uint32_t *)((_frame + 844));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ff25a;
L082ff2da:
    r2 = *(volatile uint32_t *)((_frame + 852));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ff25a;
L082ff2e0:
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x0000002Cu;
    r1 = r8;
    r0 = r9;
    r0 = ext_082357e4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ff25a;
L082ff2ee:
    r3 = r9;
    r1 = 0x06095574u;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235900(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L082ff318;
L082ff300:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ff430;
L082ff308:
    { int64_t _d = (int64_t)(r4) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000003u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ff496;
L082ff30e:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ff33e;
L082ff312:
    r4 = ~0x00000001u;
    goto L082ff25e;
L082ff318:
    r1 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    r0 = 0xE301u;
    r0 = ext_082357ec(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ff25a;
L082ff326:
    r3 = *(volatile uint32_t *)((_frame + 908));
    { int64_t _d = (int64_t)(r3) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000010u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ff25a;
L082ff32c:
    r2 = (uint32_t)(uintptr_t)(_frame + 808) + 0x00000064u;
    r1 = r7;
    r0 = 0xE301u;
    r0 = ext_082357e4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ff300;
L082ff33c:
    goto L082ff25a;
L082ff33e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 188));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082ff39a;
L082ff348:
    r2 = 0x000000BCu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = r5;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 189));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 188)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r3 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r7 + 2)));
    }
    if ((fN == fV)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 190)) = (uint32_t)r3;
    }
    r2 = 0x000000C2u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = 0xE304u;
    r0 = ext_082357e8(r0, r1, r2, r3);
    if (r0 == 0) goto L082ff388;
L082ff376:
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r0;
    r3 = 0xE304u;
L082ff37c:
    r1 = 0x0609551Eu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235958(r0, r1, r2, r3);
    goto L082ff25a;
L082ff388:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 189));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 188));
    r1 = 0x0609542Cu;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235900(r0, r1, r2, r3);
L082ff39a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L082ff3b8;
L082ff3a0:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 2)) = (uint16_t)r3;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = 0xE301u;
    r0 = ext_082357e8(r0, r1, r2, r3);
    if (r0 == 0) goto L082ff3b8;
L082ff3b0:
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r0;
    r3 = 0xE301u;
    goto L082ff37c;
L082ff3b8:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r2 = 0x000000BCu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r0 = ext_082f9308(r0, r1, r2, r3);
    r3 = 0x14247314u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r0 = ext_082f933c(r0, r1, r2, r3);
    r2 = 0x00000234u;
    r1 = r8;
    r0 = r9;
    r0 = ext_082357e8(r0, r1, r2, r3);
    if (r0 == 0) goto L082ff3e4;
L082ff3de:
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r0;
L082ff3e0:
    r3 = r9;
    goto L082ff37c;
L082ff3e4:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 189));
    r1 = 0x060953E5u;
    r4 = sh_lsl(r4, 0x00000004u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = (uint32_t)((int32_t)(r4 << 24) >> 24);
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r4;
    r3 = r9;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235900(r0, r1, r2, r3);
    goto L082ff25e;
L082ff430:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 188));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ff480;
L082ff43a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L082ff456;
L082ff440:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 190));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 2)) = (uint16_t)r3;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = 0xE301u;
    r0 = ext_082357e8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ff3b0;
L082ff456:
    r2 = 0x000000BCu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r8;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r0 = ext_082f9308(r0, r1, r2, r3);
    r3 = 0x14247314u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    r0 = ext_082f933c(r0, r1, r2, r3);
    r2 = 0x00000234u;
    r1 = r8;
    r0 = r9;
    r0 = ext_082357e8(r0, r1, r2, r3);
    if (r0 == 0) goto L082ff480;
L082ff47c:
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r0;
    goto L082ff3e0;
L082ff480:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 189));
    r1 = 0x06095393u;
    r0 = sh_lsl(r0, 0x00000004u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = (uint32_t)((int32_t)(r0 << 24) >> 24);
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235900(r0, r1, r2, r3);
    goto L082ff25e;
L082ff496:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 189));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 188));
    r1 = 0x06095333u;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r4;
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r3) + (r2) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = sh_lsl(r4, 0x00000004u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_08235900(r0, r1, r2, r3);
    r4 = (uint32_t)((int32_t)(r4 << 24) >> 24);
    goto L082ff25e;
L082ff4b6:
    r4 = ~0x00000001u;
L082ff4ba:
    if (r5 == 0) goto L082ff4cc;
L082ff4bc:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2;
    r1 = 0x060954D6u;
    r0 = ext_08235900(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08309e90(r0, r1, r2, r3);
L082ff4cc:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082fdcb4;
L082ff4d2:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2;
    r1 = 0x060954D6u;
    r0 = ext_08235900(r0, r1, r2, r3);
    r0 = r7;
    r0 = ext_08309e90(r0, r1, r2, r3);
    goto L082fdcb4;
L082ff4e6:
    r1 = 0x06096B60u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235958(r0, r1, r2, r3);
    r4 = ~0x00000001u;
    goto L082fdcb4;
L082ff4f8:
    r4 = ~0x00000001u;
    goto L082fdcb4;
L082ff500:
    r4 = ~0x00000001u;
    goto L082fdcb4;
L082ff508:
    r4 = ~0x00000001u;
    goto L082fdcb4;
L082ff510:
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082fdcb4;
    return r0;
}
