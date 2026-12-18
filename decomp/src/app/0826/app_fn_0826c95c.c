/* S865 C-conversion proof (Task FA2, 2026-12-18): C-semantic promotion.
 * Ladder: std PASS, gen 148 compared zero failures, gen2 96
 * compared zero failures, bespoke 80 compared (26 CQ + 54 HAND in
 * verify_ej.py _cases_0826c95c) zero failures; block coverage
 * 121/121.
 * The function is a multi-format session-message processor: the
 * entry buffers byte +2 selects the family by its 0x30 bits and
 * the +3 halfword (0x20/+3 == 1 first family, 0x10 the cad0
 * family, 0x20/+3 != 1 splits on the +5 halfword against +3 into
 * the ce7c / cfec / cf8c families, the last rebasing the buffer
 * by -0x13). The HAND builder forms every family in scratch and
 * models the id lookups (0x08275374 / 0x08275274 / 0x08281984),
 * the 0x08281af0 struct, the record +44 / +100 link words, the
 * +20 == 3 check and the 0x03fffff2 magic returns of 0x0827b6b0
 * and 0x08279bac per-occurrence; the record cell read by the
 * cad0 family lives at the 0x08275274 return + 0x2c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826ba2e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826be5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275274(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275374(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827601c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08279bac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827b6b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827c834(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281984(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281af0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082827a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283348(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829688c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082968cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08297288(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t app_fn_0826c95c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0826c95c;
L0826c95c:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r1 = 0x060425B0u;
    r0 = 0x0830F7B1u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r4 != 0) goto L0826c97e;
L0826c96e:
    r2 = 0x060D4530u;
    r3 = 0x0646u;
    r1 = r2 + 0x00000046u;
    r0 = r4;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826c97e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c994;
L0826c984:
    r2 = 0x060D45A5u;
    r3 = 0x0647u;
    r1 = r2 + 0x00000046u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826c994:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r1 = (r3 & 0x00000030u);
    { int64_t _d = (int64_t)(r1) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000020u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826ca94;
L0826c9a2:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826ca94;
L0826c9a6:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 = (r3 & 0x0000000Fu);
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_08275374(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    r3 = (r3 & 0x0000000Fu);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    if (!fZ) goto L0826ca58;
L0826c9c2:
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_08275274(r0, r1, r2, r3);
    if (r0 != 0) goto L0826ca08;
L0826c9cc:
    r1 = 0x0604217Au;
    r0 = 0x0830F7B1u;
    r3 = r4;
    r2 = r7;
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r2 = 0x0832BD97u;
    r3 = 0x0652u;
    r1 = r4 - 0x00000013u;
    r0 = r7;
L0826c9e4:
    r0 = ext_082824b0(r0, r1, r2, r3);
    r0 = ext_0826ba2e(r0, r1, r2, r3);
    if (r0 != 0) goto L0826c9f8;
L0826c9ee:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826c9f0:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L0826c9f8:
    r1 = 0x06042139u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826c9fc:
    r0 = 0x0830F7B1u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_08283348(r0, r1, r2, r3);
    goto L0826c9ee;
L0826ca08:
    r5 = r0 + 0x0000002Cu;
L0826ca0c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826d0a2;
L0826ca14:
    r1 = 0x0604202Au;
    r0 = 0x0830F7B1u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r3 = (r3 & 0x0000000Fu);
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_08275274(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0826ca42;
L0826ca36:
    r0 = ext_08297288(r0, r1, r2, r3);
    if (r0 != 0) goto L0826ca42;
L0826ca3c:
    r0 = r4;
    r0 = ext_0827601c(r0, r1, r2, r3);
L0826ca42:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = 0x0675u;
L0826ca48:
    r2 = 0x0832BD97u;
    { int64_t _d = (int64_t)(r1) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000013u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    goto L0826cdb2;
L0826ca58:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_08281984(r0, r1, r2, r3);
    if (r0 != 0) goto L0826ca8e;
L0826ca64:
    r1 = 0x060420E9u;
    r0 = 0x0830F7B1u;
    r3 = r4;
    r2 = r6;
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r2 = 0x0832BD97u;
    r3 = 0x00000660u;
    r1 = r4 - 0x00000013u;
    r0 = r6;
L0826ca7c:
    r0 = ext_082824b0(r0, r1, r2, r3);
    r0 = ext_0826ba2e(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c9ee;
L0826ca88:
    r1 = 0x060420A8u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826c9fc;
L0826ca8e:
    r5 = r0 + 0x00000064u;
    goto L0826ca0c;
L0826ca94:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    { int64_t _d = (int64_t)(r1) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000010u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + 0x00000009u;
    r2 = r2 & 0xFFFFu;
    if (!fZ) goto L0826cf70;
L0826caa4:
    r1 = 0x0604256Du;
    r0 = 0x0830F7B1u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 = (r3 & 0x0000000Fu);
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_08275374(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r0;
    r7 = r4 - 0x00000013u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 = (r3 & 0x0000000Fu);
    if (!fZ) goto L0826cb34;
L0826cad0:
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_08275274(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L0826cb10;
L0826cadc:
    r1 = 0x0604251Cu;
    r0 = 0x0830F7B1u;
    r3 = r4;
    r2 = r8;
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r2 = 0x0832BD97u;
    r3 = 0x068Cu;
    r1 = r7;
    r0 = r8;
    r0 = ext_082824b0(r0, r1, r2, r3);
    r0 = ext_0826ba2e(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c9ee;
L0826cb00:
    r1 = 0x060424DBu;
    r2 = r5;
L0826cb04:
    r0 = 0x0830F7B1u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_08283348(r0, r1, r2, r3);
    goto L0826c9f0;
L0826cb10:
    { uint64_t _s = (uint64_t)(r5) + (0x0000002Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x0000002Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
L0826cb12:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    if (r0 != 0) goto L0826cb70;
L0826cb16:
    r3 = r0;
    r1 = 0x060423CBu;
    r0 = 0x0830F7B1u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r2 = 0x0832BD97u;
    r3 = 0x06AAu;
    r1 = r7;
L0826cb2c:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    goto L0826cdb2;
L0826cb34:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_08281984(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L0826cb6c;
L0826cb42:
    r1 = 0x0604248Bu;
    r0 = 0x0830F7B1u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r2 = 0x0832BD97u;
    r3 = 0x069Au;
    r1 = r7;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r0 = ext_0826ba2e(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c9ee;
L0826cb66:
    r1 = 0x0604244Au;
    r2 = r5;
    goto L0826cb04;
L0826cb6c:
    { uint64_t _s = (uint64_t)(r5) + (0x00000064u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000064u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L0826cb12;
L0826cb70:
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 3));
    { int64_t _d = (int64_t)(r8) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000001u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826cdb6;
L0826cb7c:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r0 = r8;
    { uint64_t _s = (uint64_t)(r1) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = ext_08281af0(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r6 = r0;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = r3 & 0xFFFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 3)) = (uint16_t)r3;
    { uint64_t _s = (uint64_t)(r1) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826cc3c;
L0826cbb2:
    { uint64_t _s = (uint64_t)(r1) + (0x00000009u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000009u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r8;
    r0 = ext_08281af0(r0, r1, r2, r3);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r1 = r6;
    { uint64_t _s = (uint64_t)(r2) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r9 = r0;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r2 = 0x0832BD97u;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 3)) = (uint16_t)r3;
    r1 = r6 - 0x00000013u;
    r3 = 0x06B9u;
    r0 = r8;
    r0 = ext_082824b0(r0, r1, r2, r3);
    r2 = 0x0832BD97u;
    r3 = 0x06BAu;
    r1 = r7;
    r0 = r8;
    r0 = ext_082824b0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r9;
L0826cbf4:
    r5 = 0x0C000002u;
    goto L0826c9f0;
L0826cc3c:
    r1 = r7;
    r2 = 0x0832BD97u;
    r3 = 0x06BFu;
    r0 = r8;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r7;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r3 = (r3 & 0x0000000Fu);
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_08275374(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    if (!fZ) goto L0826cd16;
L0826cc68:
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & 0x0000000Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + -12)) = (uint8_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + -13)) = (uint8_t)r2;
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_08275274(r0, r1, r2, r3);
    r5 = r6 - 0x00000013u;
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c9ee;
L0826cc8a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 44));
    if (r3 == 0) goto L0826ccbc;
L0826cc8e:
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826ccbc;
L0826cc92:
    r0 = r5;
    r0 = ext_0827c834(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0826ccbc;
L0826cc9c:
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r6;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 44));
    r1 = 0x06041FA3u;
    r0 = 0x0830F7B1u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 44));
    r2 = 0x0832BD97u;
    r3 = 0x06CCu;
    { int64_t _d = (int64_t)(r1) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000013u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r9;
    r0 = ext_082824b0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 44)) = (uint32_t)r4;
L0826ccbc:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 20));
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 33)) = (uint8_t)r4;
    if (!fZ) goto L0826ccda;
L0826ccc8:
    r0 = 0x0830F7B1u;
    r1 = 0x06041F50u;
    r2 = r4;
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r0 = r5;
L0826ccd4:
    r0 = ext_0826be5c(r0, r1, r2, r3);
    goto L0826cdb2;
L0826ccda:
    r1 = r5;
    r0 = r7;
    r0 = ext_0827b6b0(r0, r1, r2, r3);
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    if (!fZ) goto L0826cd04;
L0826ccea:
    r0 = ext_0829688c(r0, r1, r2, r3);
    r3 = 0x142416FCu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = r5;
    r2 = r4;
    { uint64_t _s = (uint64_t)(r0) + (0x00000020u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000020u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08281ea4(r0, r1, r2, r3);
    r5 = r6;
    r0 = ext_082968cc(r0, r1, r2, r3);
    goto L0826c9f0;
L0826cd04:
    r0 = 0x0830F7B1u;
    r1 = 0x06041F1Bu;
    r2 = r4;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = r5;
L0826cd10:
    r0 = ext_0826be5c(r0, r1, r2, r3);
    goto L0826c9ee;
L0826cd16:
    r3 = (r3 & 0x0000000Fu);
    r1 = r7;
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_08281984(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826cda8;
L0826cd2a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 100));
    if (r3 == 0) goto L0826cd50;
L0826cd2e:
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826cd50;
L0826cd32:
    r1 = 0x06041E95u;
    r0 = 0x0830F7B1u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 100));
    r2 = 0x0832BD97u;
    r3 = 0x06E7u;
    { int64_t _d = (int64_t)(r1) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000013u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r8;
    r0 = ext_082824b0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 100)) = (uint32_t)r7;
L0826cd50:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    { uint64_t _s = (uint64_t)(r6) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r4;
    r0 = ext_08279bac(r0, r1, r2, r3);
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r6 = r6 - 0x00000013u;
    if (!fZ) goto L0826cd80;
L0826cd68:
    r0 = ext_0829688c(r0, r1, r2, r3);
    r3 = 0x142416FCu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
L0826cd74:
    { uint64_t _s = (uint64_t)(r0) + (0x00000020u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000020u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08281ea4(r0, r1, r2, r3);
    r0 = ext_082968cc(r0, r1, r2, r3);
    goto L0826c9f0;
L0826cd80:
    r1 = 0x06041E5Du;
    r0 = 0x0830F7B1u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = 0x0832BD97u;
    r3 = 0x06FAu;
    r1 = r6;
L0826cd92:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r0 = ext_0826ba2e(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c9ee;
L0826cda2:
    r1 = 0x06041E1Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826c9fc;
L0826cda8:
    r1 = 0x06041DE4u;
    r0 = 0x0830F7B1u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
L0826cdb2:
    r5 = 0x03FFFFF1u;
    goto L0826c9f0;
L0826cdb6:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 5));
    r2 = r8 + r6;
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L0826ce22;
L0826cdc4:
    r3 = r0;
    r1 = 0x06042343u;
    r0 = 0x0830F7B1u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r1 = 0x060422D2u;
    r0 = 0x0830F7B1u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r3 = (r3 & 0x0000000Fu);
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_08275274(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_08297288(r0, r1, r2, r3);
    if (r0 == 0) goto L0826ce06;
L0826cdf6:
    r2 = 0x060D460Cu;
    r3 = 0x070Fu;
    r1 = r2 + 0x00000046u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826ce06:
    r0 = r4;
    r0 = ext_0827601c(r0, r1, r2, r3);
    r3 = 0x0714u;
    r1 = r7;
    r2 = 0x0832BD97u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = 0x0715u;
    goto L0826ca48;
L0826ce22:
    r3 = r6;
    { uint64_t _s = (uint64_t)(r4) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = r8;
    { uint64_t _s = (uint64_t)(r0) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082827a8(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 3));
    r6 = r6 + r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 3)) = (uint16_t)r6;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826cf0a;
L0826ce4a:
    r1 = 0x06042290u;
    r0 = 0x0830F7B1u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0832BD97u;
    r3 = 0x0725u;
    r1 = r7;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r6;
    r0 = ext_0826ba2e(r0, r1, r2, r3);
    if (r0 == 0) goto L0826ce7c;
L0826ce6e:
    r1 = 0x0604224Fu;
    r0 = 0x0830F7B1u;
    r2 = r6;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_08283348(r0, r1, r2, r3);
L0826ce7c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 = (r3 & 0x0000000Fu);
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_08275374(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    if (!fZ) goto L0826d0d2;
L0826ce98:
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -13)) = (uint8_t)r2;
    r3 = (r3 & 0x0000000Fu);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -12)) = (uint8_t)r2;
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_08275274(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c9ee;
L0826ceb8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 44));
    r7 = r4 - 0x00000013u;
    if (r3 == 0) goto L0826ceee;
L0826cec0:
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826ceee;
L0826cec4:
    r0 = r7;
    r0 = ext_0827c834(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L0826ceee;
L0826cece:
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 44));
    r1 = 0x06041FA3u;
    r0 = 0x0830F7B1u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 44));
    r2 = 0x0832BD97u;
    r3 = 0x00000798u;
    { int64_t _d = (int64_t)(r1) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000013u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r8;
    r0 = ext_082824b0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 44)) = (uint32_t)r5;
L0826ceee:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 20));
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 33)) = (uint8_t)r4;
    if (!fZ) goto L0826d0a6;
L0826cefc:
    r0 = 0x0830F7B1u;
    r1 = 0x06041F50u;
    r2 = r4;
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r0 = r7;
    goto L0826ccd4;
L0826cf0a:
    r2 = 0x0832BD97u;
    r3 = 0x00000730u;
    r1 = r7;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r0 = ext_0826ba2e(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c9ee;
L0826cf22:
    r1 = 0x0604220Eu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826c9fc;
L0826cf70:
    { uint64_t _s = (uint64_t)(r6) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826ce7c;
L0826cf76:
    { int64_t _d = (int64_t)(r1) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000020u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826cf86;
L0826cf7a:
    r2 = 0x0832BD97u;
    r3 = 0x073Eu;
    r1 = r4 - 0x00000013u;
    goto L0826cb2c;
L0826cf86:
    { uint64_t _s = (uint64_t)(r6) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { int64_t _d = (int64_t)(r2) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r6)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L0826cfec;
L0826cf8c:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 = (r3 & 0x0000000Fu);
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_08275374(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 - 0x00000013u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r3 = (r3 & 0x0000000Fu);
    if (!fZ) goto L0826cfcc;
L0826cfaa:
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_08275274(r0, r1, r2, r3);
    if (r0 != 0) goto L0826cfc2;
L0826cfb4:
    r2 = 0x060D4654u;
    r3 = 0x0747u;
    r1 = r2 + 0x00000046u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826cfc2:
    r3 = 0x0749u;
L0826cfc6:
    r2 = 0x0832BD97u;
    r1 = r4;
    goto L0826cb2c;
L0826cfcc:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_08281984(r0, r1, r2, r3);
    if (r0 != 0) goto L0826cfe6;
L0826cfd8:
    r2 = 0x060D469Fu;
    r3 = 0x074Eu;
    r1 = r2 + 0x00000046u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826cfe6:
    r3 = 0x0754u;
    goto L0826cfc6;
L0826cfec:
    r1 = 0x060421CBu;
    r0 = 0x0830F7B1u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 = (r3 & 0x0000000Fu);
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_08275374(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    r3 = (r3 & 0x0000000Fu);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    if (!fZ) goto L0826d076;
L0826d014:
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_08275274(r0, r1, r2, r3);
    if (r0 != 0) goto L0826d038;
L0826d01e:
    r1 = 0x0604217Au;
    r0 = 0x0830F7B1u;
    r3 = r4;
    r2 = r6;
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r2 = 0x0832BD97u;
    r3 = 0x0764u;
    r1 = r4 - 0x00000013u;
    r0 = r6;
    goto L0826c9e4;
L0826d038:
    r5 = r0 + 0x0000002Cu;
L0826d03c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    if (r3 == 0) goto L0826d0a2;
L0826d040:
    r1 = 0x0604202Au;
    r0 = 0x0830F7B1u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r3 = (r3 & 0x0000000Fu);
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_08275274(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0826d06e;
L0826d062:
    r0 = ext_08297288(r0, r1, r2, r3);
    if (r0 != 0) goto L0826d06e;
L0826d068:
    r0 = r4;
    r0 = ext_0827601c(r0, r1, r2, r3);
L0826d06e:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = 0x0787u;
    goto L0826ca48;
L0826d076:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_08281984(r0, r1, r2, r3);
    if (r0 != 0) goto L0826d09c;
L0826d082:
    r1 = 0x060420E9u;
    r0 = 0x0830F7B1u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r2 = 0x0832BD97u;
    r3 = 0x0772u;
    r1 = r4 - 0x00000013u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826ca7c;
L0826d09c:
    r5 = r0 + 0x00000064u;
    goto L0826d03c;
L0826d0a2:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r4;
    goto L0826cbf4;
L0826d0a6:
    r1 = r7;
    r0 = r6;
    r0 = ext_0827b6b0(r0, r1, r2, r3);
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if (!fZ) goto L0826d0c4;
L0826d0b6:
    r0 = ext_0829688c(r0, r1, r2, r3);
    r3 = 0x142416FCu;
    r2 = r4;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = r7;
    goto L0826cd74;
L0826d0c4:
    r0 = 0x0830F7B1u;
    r1 = 0x06041F1Bu;
    r2 = r4;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = r7;
    goto L0826cd10;
L0826d0d2:
    r3 = (r3 & 0x0000000Fu);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_08281984(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826cda8;
L0826d0e8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 100));
    if (r3 == 0) goto L0826d110;
L0826d0ec:
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826d110;
L0826d0f0:
    r1 = 0x06041E95u;
    r0 = 0x0830F7B1u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 100));
    r2 = 0x0832BD97u;
    r3 = 0x07B4u;
    { int64_t _d = (int64_t)(r1) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000013u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 100)) = (uint32_t)r3;
L0826d110:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    { uint64_t _s = (uint64_t)(r4) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r5;
    r0 = ext_08279bac(r0, r1, r2, r3);
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r4 = r4 - 0x00000013u;
    if (!fZ) goto L0826d136;
L0826d128:
    r0 = ext_0829688c(r0, r1, r2, r3);
    r3 = 0x142416FCu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = r4;
    goto L0826cd74;
L0826d136:
    r1 = 0x06041E5Du;
    r0 = 0x0830F7B1u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = 0x0832BD97u;
    r3 = 0x07C6u;
    r1 = r4;
    goto L0826cd92;
    return r0;
}
