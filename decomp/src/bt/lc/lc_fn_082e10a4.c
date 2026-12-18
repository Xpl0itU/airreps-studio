/*
 * lc_fn_082e10a4 -- S865 stock function at 0x082e10a4.
 *
 * C conversion (Task EV, 2026-12-18) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, full chain, 2026-12-18): standard seeded differential PASS; generic directed corpora 148+96 compared, zero failures; bespoke 2 hand cases compared, zero failures; block coverage 15/15. The 3 residual blocks (Task ES ceiling) fell to a mixed-model hand corpus in verify_ej.py (HAND 0x082e10a4): ext_08309720 return sequences [0, 1] and [1, 0] with the entry gate byte [r4+0x2c8] poked 0 and the struct halfword [0x04026fc4] poked 0x40 for the stride-0x134 sign arm.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d5058(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d7c08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309500(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309720(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083098c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309a10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a240(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t lc_fn_082e10a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082e10a4;
L082e10a4:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r6 = 0x04026C30u;
    r5 = r5 + r0;
    r7 = 0x00000134u;
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r7 = r7 * r9;
    { uint64_t _s = (uint64_t)(r6) + (r7);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r10 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 712));
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e14b6;
L082e10ca:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1008)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 60));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1016)) = (uint32_t)r3;
    r0 = ext_082d5058(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 728)) = (uint32_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 7));
    r3 = (r3 & ~0x00000010u) | ((r10 << 4) & 0x00000010u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 7)) = (uint8_t)r3;
    r0 = ext_083098c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 728));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 724)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 728));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 728));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 13)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 728));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 11));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 14)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 728));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 15)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 728));
    r1 = 0x060D163Eu;
    r3 = (r3 >> 0) & 0x0000001Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 16)) = (uint8_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 728));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 16));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 12));
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r2;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 46));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 940)) = (uint16_t)r3;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 942)) = (uint16_t)r2;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 45));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 938));
    r2 = (r2 & ~0x00000002u) | ((r1 << 1) & 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 938)) = (uint8_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    r3 = sh_lsl(r3, 0x00000003u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (uint32_t)(r2 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r2 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r2);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 798)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 714)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 44));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 944)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1004)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1006)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r0 = r7 + 0x00000384u;
    { uint64_t _s = (uint64_t)(r3) + (0x00000018u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000018u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 713)) = (uint8_t)r3;
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r0 + r6;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r0 = r7 + 0x000003A0u;
    r1 = r10;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + r6;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = r4 + 0x00000380u;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 908));
    r1 = 0x14208C18u;
    r2 = sh_lsr(r2, 0x00000005u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r11 = 0x00000170u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + (r2 << 1)));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 936)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 23));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 964)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 25));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 970)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 27));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 724));
    r2 = (r2 >> 0) & 0x0000000Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 716)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 27));
    r2 = (r2 >> 4) & 0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 717)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 28));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 8));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = (r0 & ~0x00000002u) | ((r2 << 1) & 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 8)) = (uint8_t)r0;
    r0 = r7 + 0x000002CEu;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x0000001Du;
    r0 = r0 + r6;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 944));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 35));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 962)) = (uint16_t)r2;
    r11 = r11 * r3 + r6;
    r2 = 0x1724u;
    lr_ = r4 + 0x000003CCu;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r11 + r2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 966)) = (uint16_t)r2;
    r2 = 0x15E4u;
    r8 = r7 + 0x000003CCu;
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + r2));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 10));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 960)) = (uint16_t)r2;
    r2 = r11 + 0x00001600u;
    { uint64_t _s = (uint64_t)(r2) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 4);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)lr_ + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)lr_ + 4) = r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 112));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r8 = r8 + r6;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 108));
    *(volatile uint16_t *)((_frame + 956)) = (uint16_t)r2;
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    r2 = r8;
    r0 = r8;
    r0 = ext_0830a240(r0, r1, r2, r3);
    r2 = 0x1654u;
    r1 = r7 + 0x000003A8u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + r2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 998)) = (uint16_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 40));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 764)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 776)) = (uint16_t)r2;
    r1 = r1 + r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 802)) = (uint8_t)r10;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 952)) = (uint8_t)r10;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 712)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 2));
    r3 = *(volatile uint32_t *)((_frame + 948));
    r2 = (r2 & ~0x0000000Cu);
    r2 = (r2 | 0x0000000Cu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 2)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 728));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 715)) = (uint8_t)r10;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 728));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 18));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint8_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 728));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 19));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 5)) = (uint8_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 728));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 6)) = (uint8_t)r1;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 960));
    r2 = sh_lsr(r2, 0x00000005u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = (r1 & ~0x000000E0u) | ((r2 << 5) & 0x000000E0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint8_t)r1;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 964));
    r0 = ext_082d7c08(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 998));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 964));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1000)) = (uint16_t)r0;
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 960));
    *(volatile uint16_t *)((_frame + 972)) = (uint16_t)r10;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r10 = r7 + 0x000003D4u;
    r0 = sh_lsl(r0, 0x00000002u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r10 = r10 + r6;
    r4 = sh_lsl(r3, 0x00000010u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r0;
    r2 = r10;
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000038u;
    r0 = r8;
    if (fN) goto L082e14bc;
L082e1306:
    r0 = ext_0830a240(r0, r1, r2, r3);
L082e130a:
    r4 = 0x00000134u;
    r5 = r7 + 0x000003DCu;
    r4 = r4 * r9 + r6;
    r5 = r5 + r6;
    r2 = r5;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 764));
    r1 = r10;
    r0 = ext_08309500(r0, r1, r2, r3);
    r1 = r5;
    r0 = r8;
    r0 = ext_08309720(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000030u;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e14c2;
L082e1334:
    r1 = r8;
    r0 = r5;
    r0 = ext_0830a240(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 776));
    r2 = sh_lsl(r3, 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = *(volatile uint32_t *)((_frame + 960));
    r3 = r2 ? (r3 / r2) : 0;
L082e1348:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1002)) = (uint16_t)r3;
    r4 = 0x00000134u;
    r4 = r4 * r9 + r6;
    r1 = r5;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1002));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 776));
    r3 = r2 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsl(r3, 0x00000002u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r0 = r8;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 980)) = (uint16_t)r3;
    r0 = ext_08309720(r0, r1, r2, r3);
    r2 = r7 + 0x00000300u;
    r2 = r2 + r6;
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000040u;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e14da;
L082e137e:
    r0 = r5;
    r0 = ext_0830a240(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 916));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1002));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 728));
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L082e1392:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 10)) = (uint16_t)r3;
    r2 = 0x00000134u;
    r2 = r2 * r9 + r6;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 728));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 916));
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 10));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 968)) = (uint16_t)r7;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = sh_lsl(r0, 0x00000010u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 796)) = (uint16_t)r7;
    if (!fN) goto L082e13c4;
L082e13b4:
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = r0 & 0xFFFFu;
    { int64_t _d = (int64_t)(r0) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000009u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = r7 + 0x0000000Au;
    }
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 796)) = (uint16_t)r3;
L082e13c4:
    r2 = 0x00000134u;
    r5 = r2 * r9 + r6;
    r2 = r2 * r9 + r6;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 970));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 768));
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 776));
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 772));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 780)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = r7 - r3;
    }
    if ((!fC || fZ)) {
        r3 = r3 - r7;
    }
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 936));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 784)) = (uint16_t)r4;
    r5 = r7 + 0x000000FAu;
    r5 = r5 * r12;
    r3 = r5 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0x04E2u;
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 962));
    r3 = r5 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0x000F4240u;
    r3 = r5 ? (r3 / r5) : 0;
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 966));
    r2 = *(volatile uint32_t *)((_frame + 944));
    { int64_t _d = (int64_t)(r5) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r12)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r12 = r5 - r12;
    }
    if ((!fC || fZ)) {
        r12 = r12 - r5;
    }
    r5 = 0x00000170u;
    r5 = r5 * r2 + r6;
    goto L082e143c;
L082e143c:
    lr_ = 0x00000134u;
    r2 = r5 + 0x00001660u;
    r6 = lr_ * r9 + r6;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 998));
    lr_ = r2 + 0x000000FAu;
    lr_ = lr_ * r8;
    r12 = r12 * lr_;
    r2 = r2 + r7;
    lr_ = 0x04E2u;
    r12 = lr_ * r12;
    r7 = r2 + 0x000000FAu;
    lr_ = 0x000F4240u;
    r12 = lr_ ? (r12 / lr_) : 0;
    r2 = r3 + r12;
    { uint64_t _s = (uint64_t)(r3) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 + r12;
    r2 = r7 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = lr_ ? (r2 / lr_) : 0;
    r3 = r3 + r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 996)) = (uint16_t)r3;
    r3 = 0x15E4u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 992));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 988));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 976));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 972));
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 920)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 920)) + 4) = r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 10));
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r2;
    r1 = 0x060D1675u;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L082e14b6:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082e14bc:
    r0 = ext_08309a10(r0, r1, r2, r3);
    goto L082e130a;
L082e14c2:
    r1 = r5;
    r0 = r8;
    r0 = ext_0830a240(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 776));
    r2 = sh_lsl(r3, 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = *(volatile uint32_t *)((_frame + 960));
    r3 = r2 ? (r3 / r2) : 0;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L082e1348;
L082e14da:
    r0 = r5;
    r0 = ext_08309a10(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 916));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1002));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 728));
    r3 = r3 + r1;
    goto L082e1392;
    return r0;
}
