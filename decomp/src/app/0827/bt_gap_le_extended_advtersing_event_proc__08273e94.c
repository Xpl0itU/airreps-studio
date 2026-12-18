/* S865 C-conversion proof (Task FA2, 2026-12-18): C-semantic promotion.
 * Ladder: std PASS, gen 148 compared zero failures, gen2 96
 * compared zero failures, bespoke 66 compared (32 HAND in
 * verify_ej.py _cases_08273e94 plus the merged CQ/synth
 * corpus) zero failures; block coverage 93/93.
 * The function is a message-id dispatcher: entry r0 == 0
 * selects on the id in r1 (the 0x0c002039..0x0c002040 TBB
 * family, the 0x0c01123e request arm, and the 0x0c01133e /
 * 0x0c0100f6 send arms). The HAND builder forms the request
 * buffer and the 0x08281ef2 / 0x08281984 result records in
 * scratch (their +0xc / +0xd state bytes, +0x68 link and the
 * +0x1a / +0x1b steering bytes on the 0x08281984 result),
 * pokes the [0x14241518 + 0x138] list head to a formed
 * two-node list or to 0, and models the 0x08281a7a /
 * 0x08283808 returns; 0x0826bfb0 is modelled to a fixed
 * return in the request arm because its pass-through would
 * leak the frame address sp+0x20 into the result.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827117c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271234(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08273b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08273e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281984(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281a7a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283290(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283808(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t bt_gap_le_extended_advtersing_event_proc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08273e94;
L08273e94:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r0;
    r6 = r1;
    r5 = r2;
    r4 = r3;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    r3 = r1;
    r0 = 0x0830F803u;
    r1 = 0x0604882Du;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r7 == 0) goto L08273ed8;
L08273eb2:
    r0 = ext_08283290(r0, r1, r2, r3);
    r2 = 0x060D71BFu;
    r3 = 0x03A2u;
    r1 = r2 + 0x0000004Du;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x03FFFFF1u;
    r0 = 0x24000003u;
    *(volatile uint8_t *)((_frame + 992)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000020u;
L08273ed2:
    r0 = ext_08272104(r0, r1, r2, r3);
    goto L082741ee;
L08273ed8:
    if (r4 != 0) goto L08273eea;
L08273eda:
    r2 = 0x060D722Eu;
    r3 = 0x000003A8u;
    r1 = r2 + 0x0000004Du;
    r0 = r4;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08273eea:
    r3 = 0x0C002040u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08273f0a;
L08273ef0:
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08273f28;
L08273ef6:
    r3 = 0xF3FFDFC7u;
    r3 = r3 + r6;
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08273f28;
L08273efe:
    switch (r3) {
    case 0: goto L0827402a;
    case 1: goto L08273f28;
    case 2: goto L08273f28;
    case 3: goto L08273f2c;
    case 4: goto L08273f9a;
    case 5: goto L08273f28;
    case 6: goto L08273f28;
    case 7: goto L08273fbe;
    default: return r0; }
L08273f0a:
    r3 = 0x0C01123Eu;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08274164;
L08273f12:
    r3 = r3 + 0x00000100u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08274334;
L08273f1c:
    r3 = r3 - 0x00001240u;
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827434a;
L08273f28:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08273f78;
L08273f2c:
    r0 = r4;
    r0 = ext_08281a7a(r0, r1, r2, r3);
    r1 = 0x060487A7u;
    r3 = r0;
    r4 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0830F803u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x14241518u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 312));
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r0 = r5 & 0xFFu;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)((_frame + 992)) = (uint8_t)r0;
    *(volatile uint8_t *)((_frame + 993)) = (uint8_t)r3;
    if (r4 != 0) goto L08273f5c;
L08273f58:
    r0 = ext_08273b50(r0, r1, r2, r3);
L08273f5c:
    r3 = sh_lsr(r5, 0x00000010u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08273f6a;
L08273f62:
    r0 = 0x10000033u;
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000020u;
    r1 = r4;
    goto L08273f74;
L08273f6a:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08273f80;
L08273f6e:
    r0 = 0x10000022u;
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000020u;
    r1 = r4;
L08273f74:
    r0 = ext_08272104(r0, r1, r2, r3);
L08273f78:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08273f80:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08273f8c;
L08273f84:
    r0 = 0x10000006u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    goto L08273f74;
L08273f8c:
    r1 = 0x06048747u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08273f92:
    r0 = 0x0830F803u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    goto L08273ff6;
L08273f9a:
    r0 = r4;
    r0 = ext_08281a7a(r0, r1, r2, r3);
    r1 = 0x0604870Au;
    r3 = r0;
    r4 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0830F803u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 993)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08273f62;
L08273fb8:
    r0 = ext_08273e20(r0, r1, r2, r3);
    goto L08273f62;
L08273fbe:
    r0 = r4;
    r0 = ext_08281a7a(r0, r1, r2, r3);
    r1 = 0x060486C7u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r0 = 0x0830F803u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x14241518u;
    r1 = 0x08273871u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 312));
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r5;
    r2 = r5 & 0xFFu;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r3 = r0;
    if (r0 != 0) goto L08273ffa;
L08273fe8:
    r2 = 0x060D7282u;
    r3 = 0x03D5u;
    r1 = r2 + 0x0000004Du;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08273ff6:
    r4 = 0x03FFFFF1u;
    goto L08273f78;
L08273ffa:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 13));
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827401a;
L08274000:
    if (r4 != 0) goto L08274008;
L08274002:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 13)) = (uint8_t)r2;
    goto L08274012;
L08274008:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 13)) = (uint8_t)r0;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827400e:
    r0 = ext_0827117c(r0, r1, r2, r3);
L08274012:
    r0 = 0x10000036u;
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000020u;
    r1 = r4;
    goto L08273ed2;
L0827401a:
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08274012;
L0827401e:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08274002;
L08274022:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 13)) = (uint8_t)r4;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    goto L0827400e;
L0827402a:
    r0 = r4;
    r0 = ext_08281a7a(r0, r1, r2, r3);
    r1 = 0x06048684u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r0 = 0x0830F803u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x203Cu;
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r3;
    r3 = 0x14241518u;
    r1 = 0x08273871u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 312));
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r5;
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000001Cu;
    r2 = r5 & 0xFFu;
    *(volatile uint8_t *)((_frame + 994)) = (uint8_t)r6;
    *(volatile uint32_t *)((_frame + 995)) = (uint32_t)r7;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    if (r0 == 0) goto L0827409c;
L08274066:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827408c;
L0827406c:
    if (r4 != 0) goto L08274072;
L0827406e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint8_t)r6;
    goto L0827407e;
L08274072:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint8_t)r3;
    r1 = r6;
    r0 = r3;
L0827407a:
    r0 = ext_0827117c(r0, r1, r2, r3);
L0827407e:
    r3 = sh_lsr(r5, 0x00000010u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082740a0;
L08274084:
    r0 = 0x10000034u;
    r2 = r7;
    r1 = r4;
    goto L08273ed2;
L0827408c:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827407e;
L08274090:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827406e;
L08274094:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint8_t)r4;
    r1 = r6;
    r0 = r4;
    goto L0827407a;
L0827409c:
    r4 = 0x03FFFFF1u;
    goto L0827407e;
L082740a0:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082740d0;
L082740a4:
    r3 = *(volatile uint8_t *)((_frame + 989));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082740b4;
L082740ac:
    r0 = 0x10000021u;
    r2 = r7;
    r1 = r4;
    goto L08273ed2;
L082740b4:
    if (r4 != 0) goto L082740c8;
L082740b6:
    r2 = 0x08273E95u;
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000020u;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08273f78;
L082740c8:
    r0 = 0x10000022u;
    r2 = r7;
    r1 = r4;
    goto L08273ed2;
L082740d0:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082740f8;
L082740d4:
    r3 = *(volatile uint8_t *)((_frame + 989));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082740f0;
L082740dc:
    if (r4 != 0) goto L082740f0;
L082740de:
    r2 = 0x08273E95u;
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000020u;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08273f78;
L082740f0:
    r0 = 0x10000006u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    goto L08273ed2;
L082740f8:
    r1 = 0x06048624u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08273f92;
L08274164:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r5 = 0x14241518u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = 0x060485BCu;
    r0 = 0x0830F803u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r1 = 0x08273871u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 312));
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r6 = r0;
    if (r0 != 0) goto L0827419c;
L0827418e:
    r2 = 0x060D72F2u;
    r3 = 0x0421u;
    r1 = r2 + 0x0000004Du;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827419c:
    { uint64_t _s = (uint64_t)(r4) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000001Cu;
    r0 = ext_08283798(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 12)) = (uint8_t)r0;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08274322;
L082741b2:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r0 = ext_08281984(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L082741f2;
L082741bc:
    r2 = r0;
    r1 = 0x0604680Eu;
    r0 = 0x0830F803u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r5 = 0x00000009u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082741c8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827432c;
L082741d0:
    r3 = 0x203Cu;
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 994)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r6) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 995)) = (uint32_t)r3;
    r2 = 0x08273E95u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000020u;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
L082741ee:
    r4 = r0;
    goto L08273f78;
L082741f2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 26));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 104));
    r3 = (r3 | 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 26)) = (uint8_t)r3;
    if (r7 != 0) goto L0827420e;
L082741fe:
    r2 = 0x060D7362u;
    r3 = 0x042Fu;
    r1 = r2 + 0x0000004Du;
    r0 = r7;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827420e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 312));
L08274212:
    if (r3 == 0) goto L08274224;
L08274214:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    if (r2 != 0) goto L0827421e;
L08274218:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 13));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082742bc;
L0827421e:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08271234(r0, r1, r2, r3);
L08274224:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 11));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 29)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7 + 0x0000001Eu;
    r5 = r4 + 0x0000001Bu;
    r8 = r7 + 0x0000001Du;
    if (!fZ) goto L082742c0;
L08274238:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r6) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = r5;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x0000001Cu;
    r0 = r4 + 0x0000002Au;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 29)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 27)) = (uint8_t)r3;
L08274262:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 47));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 46));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 45));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 43));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 42));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    r1 = 0x06048559u;
    r0 = 0x0830F803u;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 26));
    r5 = (r5 & 0x00000002u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082741c8;
L0827429c:
    r2 = r7;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x1000000Au;
    r0 = ext_08272104(r0, r1, r2, r3);
    r3 = 0x045Eu;
    r2 = 0x0832C526u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 104));
    r5 = r0;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 104)) = (uint32_t)r3;
    goto L082741c8;
L082742bc:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    goto L08274212;
L082742c0:
    _res = (r3 & 0x000000FDu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = 0x1424152Cu;
    }
    if (!fZ) {
        r1 = r6 + 0x00000005u;
    }
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = r5;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 27));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08274318;
L082742e0:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r7 + 0x0000000Au;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41)) = (uint8_t)r3;
    r1 = 0x0832C471u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08283808(r0, r1, r2, r3);
    r3 = r0;
    r0 = r4 + 0x0000002Au;
    if (r3 == 0) goto L08274306;
L082742fc:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
L08274300:
    r0 = ext_08283798(r0, r1, r2, r3);
    goto L08274262;
L08274306:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 27));
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41)) = (uint8_t)r3;
    }
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x0000001Cu;
    goto L08274300;
L08274318:
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r4 + 0x00000029u;
    goto L08274300;
L08274322:
    r5 = r1;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0827117c(r0, r1, r2, r3);
    goto L082741c8;
L0827432c:
    r0 = 0x1000002Bu;
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000001Cu;
    r1 = r5;
    goto L08273ed2;
L08274334:
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r4 = (uint32_t)_ea;
    r1 = 0x0604851Bu;
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = 0x1000002Cu;
    r2 = r4;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08273ed2;
L0827434a:
    r0 = 0x10000038u;
    { uint64_t _s = (uint64_t)(r4) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08273ed2;
    return r0;
}
