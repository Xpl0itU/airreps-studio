/*
 * ll_fn_082b7028 -- S865 stock function at 0x082b7028 (ledger extent 692 bytes).
 *
 * C conversion (Task EE, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ee.py, 2026-12-15): span 692; standard seeded
 * differential PASS; generic directed corpora compared, zero
 * failures; bespoke corpus 7 hand-built steering cases, zero
 * failures; block coverage 54/54. TBH state machine in the
 * 0x082b506c family (state = byte[a0], global struct via the
 * function's own literal slot): the bespoke cases drive states
 * 0/1/2/4/6 with per-call callee-return models (entry gate
 * 0x82d2d38 [1, 0] so the loop-back exits; 0x82b5ae0 returning
 * 0xFF for the allocation chain and 2 for the cleanup arm;
 * 0x82d2ac4 [0, struct] for the case-2 retry; case-4's
 * 0x82d2cc6 / 0x82d2b0a fallback pair; case-1's two literal flag
 * bytes; case-6's linked-object byte). DZ base ladder had 40/54.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082aeae2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082af3a6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082afe48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5ae0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5b2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5b6c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5e48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b6610(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b66f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b6910(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0364(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d03cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0448(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d04f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d08a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d1942(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d198a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d287c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2ac4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2b0a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2cc6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083090a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t ll_fn_082b7028(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t s16 = 0;
    uint32_t s17 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082b7028;
L082b7028:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(uint32_t *)(_frame + 980) = s16;
    *(uint32_t *)(_frame + 984) = s17;
    r3 = 0x14242404u;
    r10 = 0x0832FD93u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r11 = 0x0832E881u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 432));
    s17 = r3;
    r7 = r0;
    r9 = 0x00000000u;
L082b704e:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = r7;
    r0 = ext_082d2d38(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b7178;
L082b705c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082b72ce;
L082b7064:
    switch (r3) {
    case 0: goto L082b7078;
    case 1: goto L082b717e;
    case 2: goto L082b71be;
    case 3: goto L082b7206;
    case 4: goto L082b7226;
    case 5: goto L082b7278;
    case 6: goto L082b728e;
    case 7: goto L082b72c6;
    default: return r0; }
L082b7078:
    r3 = r5 + 0x00000190u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000001Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r3;
    s16 = r3;
    r0 = ext_082d287c(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b71b2;
L082b7092:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    { uint64_t _s = (uint64_t)(r0) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 424));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint32_t *)((_frame + 972));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r0 = ext_082b5ae0(r0, r1, r2, r3);
    r8 = r0;
    if (r6 == 0) goto L082b70b8;
L082b70ac:
    r2 = 0x0874u;
    r1 = r10;
    r0 = r11;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082b70b8:
    { int64_t _d = (int64_t)(r8) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x000000FFu)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b7112;
L082b70be:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082afe48(r0, r1, r2, r3);
    if (r0 == 0) goto L082b70f8;
L082b70c6:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082b5b2c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 424));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 10)) = (uint16_t)r3;
    r8 = r0;
L082b70d6:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b70f8;
L082b70dc:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d04f0(r0, r1, r2, r3);
    if (r0 == 0) goto L082b70f8;
L082b70e4:
    r0 = r8;
    r0 = ext_082d03cc(r0, r1, r2, r3);
    r6 = r0;
    if (r0 == 0) goto L082b70f8;
L082b70ee:
    r1 = r0;
    r0 = r5;
    r0 = ext_082d0364(r0, r1, r2, r3);
    if (r0 != 0) goto L082b7142;
L082b70f8:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 432)) = (uint32_t)r3;
L082b70fe:
    r0 = s17;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000001Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082aeae2(r0, r1, r2, r3);
    if (r0 == 0) goto L082b716e;
L082b710e:
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b715e;
L082b7112:
    { int64_t _d = (int64_t)(r8) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000001u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082b70f8;
L082b7118:
    r0 = 0x1424281Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 424));
    r8 = (uint32_t)((int32_t)(r8 << 16) >> 16);
    r8 = sh_lsl(r8, 4u) - r8;
    r8 = r0 + sh_lsl(r8, 3u);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 10));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b70d6;
L082b7134:
    r2 = 0x087Cu;
    r1 = r10;
    r0 = r11;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082b70d6;
L082b7142:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 242)) = (uint8_t)r3;
    r0 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 432)) = (uint32_t)r6;
    r1 = r6;
    r0 = ext_082b66f8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 5));
    { int64_t _d = (int64_t)(r3) - (0x00000063u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000063u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082b70fe;
L082b715c:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082b715e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b704e;
L082b7166:
    r0 = r4;
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082b704e;
L082b716e:
    r0 = s16;
    r1 = r4;
    r0 = ext_083090a0(r0, r1, r2, r3);
L082b7178:
    r9 = 0x00000001u;
    goto L082b71b2;
L082b717e:
    r3 = 0x142423C4u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r2 = sh_lsl(r3, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082b7190;
L082b7186:
    r3 = 0x142422A4u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 150));
    r3 = sh_lsl(r3, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082b719a;
L082b7190:
    r3 = 0x0000001Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 14)) = (uint8_t)r3;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082b7196:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r3;
    goto L082b704e;
L082b719a:
    r1 = r6;
    r0 = r5;
    r0 = ext_082b5e48(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b7178;
L082b71a6:
    r1 = 0x00000019u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_082af3a6(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082b71b0:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r3;
L082b71b2:
    r0 = r9;
    s16 = *(uint32_t *)(_frame + 980);
    s17 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082b71be:
    r8 = r5 + 0x00000190u;
    r1 = 0x2066u;
    r0 = r8;
    r0 = ext_082d2ac4(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082b71ea;
L082b71d0:
    r0 = 0x00000009u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    r2 = 0x9C40u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 8)) = (uint16_t)r0;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7 + 0x00000010u;
    r0 = ext_082d2e0c(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b715e;
L082b71ea:
    r1 = 0x2067u;
    r0 = r8;
    r0 = ext_082d2ac4(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b71b2;
L082b71fa:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 14)) = (uint8_t)r3;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b715e;
L082b7206:
    r0 = r7;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r2 = r6;
    r1 = r5;
    r0 = ext_082b6610(r0, r1, r2, r3);
    r0 = r7 + 0x00000010u;
    r0 = ext_082d198a(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 242)) = (uint8_t)r3;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b71b0;
L082b7226:
    r8 = r5 + 0x00000190u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000021u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_082d287c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082b7252;
L082b7238:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = r6;
    r0 = r0 + r4;
    r0 = ext_082b6910(r0, r1, r2, r3);
    r0 = r7 + 0x00000018u;
    r0 = ext_082d1942(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 12)) = (uint8_t)r3;
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b715e;
L082b7252:
    r1 = 0x00000020u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_082d2cc6(r0, r1, r2, r3);
    if (r0 != 0) goto L082b726c;
L082b725c:
    r1 = 0x0000001Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_082d2b0a(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b71b2;
L082b726a:
    r0 = 0x00000011u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082b726c:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 14)) = (uint8_t)r0;
    r0 = r7 + 0x00000018u;
    r0 = ext_082d1942(r0, r1, r2, r3);
    goto L082b710e;
L082b7278:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 14));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000001Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082aeae2(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b7178;
L082b728a:
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b7196;
L082b728e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 266));
    r3 = (r3 & ~0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 266)) = (uint8_t)r3;
    if (r6 == 0) goto L082b72b4;
L082b729c:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 88));
    r0 = r6;
    r0 = ext_082d08a4(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_082d0448(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    if (r3 != 0) goto L082b72b4;
L082b72ae:
    r0 = r4;
    r0 = ext_082b5b6c(r0, r1, r2, r3);
L082b72b4:
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 242)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 432)) = (uint32_t)r3;
L082b72c0:
    r9 = 0x00000002u;
    goto L082b71b2;
L082b72c6:
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 242)) = (uint8_t)r3;
    goto L082b72c0;
L082b72ce:
    r2 = 0x0925u;
    r1 = r10;
    r0 = r11;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082b71b2;
    return r0;
}
