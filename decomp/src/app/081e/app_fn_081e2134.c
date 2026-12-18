/* S865 C-conversion proof (Task FA2, 2026-12-18): C-semantic promotion.
 * Ladder: std PASS, gen 146 compared zero failures, gen2 96
 * compared zero failures, bespoke 21 compared (all HAND in
 * verify_ej.py _cases_081e2134) zero failures; block coverage
 * 100/100.
 * Sibling of 0x083453c0 on the same record table
 * ([0x14206db0] + index * 0x38), the same 0x0830e3a8
 * descriptor table and the same 0x1422f844 selector table.
 * Entry r1 selects the walk arm (1), the fetch arm under the
 * +0x34 sizing callback (7) and six selector-table scans
 * (2/3/4/5/6/8). The HAND builder pokes the descriptor
 * fields to the FB indirect-call target, forms the record in
 * scratch, models the fetch callbacks with register-relative
 * writes forming their frame outs, and zeroes the selector
 * table before setting the scan records (seeded RAM there
 * otherwise supplies stray callback pointers). The last
 * block, 0x081e247a, is reached only through the wrapped-sum
 * route: [sp+0x14] + [sp+0x18] wraps below [sp+0x24] at
 * 0x081e23c0 while [sp+0x18] alone is unsigned-above
 * [sp+0x24] - [sp+0x14] at 0x081e242a.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e1eac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e1fec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e20a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e303c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e3040(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309d40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_081e2134(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e2134;
L081e2134:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 948)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 948)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = 0x14206DB0u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r7 = r1;
    r6 = 0x00000038u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000013u;
    r4 = r0;
    r5 = r2;
    r6 = r6 * r0 + r3;
    r0 = ext_08309d40(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r11 = r0;
    { int64_t _d = (int64_t)(r1) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000007u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081e2622;
L081e2164:
    switch (r1) {
    case 0: goto L081e2178;
    case 1: goto L081e25d0;
    case 2: goto L081e24fa;
    case 3: goto L081e253e;
    case 4: goto L081e24b6;
    case 5: goto L081e2582;
    case 6: goto L081e2350;
    case 7: goto L081e2614;
    default: return r0; }
L081e2178:
    r0 = r4;
    r0 = ext_081e1eac(r0, r1, r2, r3);
    r9 = 0x0830E3A8u;
    r5 = r0;
L081e2184:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e2228;
L081e2188:
    r3 = *(volatile uint8_t *)((_frame + 947));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + (r3 << 2)));
    r10 = r11 & 0xFFu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    { uint64_t _s = (uint64_t)(r5) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    r3 = r3 + r0;
    r8 = r0;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    if ((!fC || fZ)) goto L081e222e;
L081e21ac:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    r1 = 0x0601852Au;
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 + r0;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 928)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 928)) + 4) = r5;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338E80u;
    r3 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081e21ce:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 948)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 948)) + 4) = r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 32));
    if (r3 == 0) goto L081e21ea;
L081e21d8:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 32));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 36));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000018u;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000028u;
    r3 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000014u;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000020u;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r7)(r0, r1, r2, r3);
L081e21ea:
    r3 = *(volatile uint32_t *)((_frame + 960));
    r1 = *(volatile uint32_t *)((_frame + 952));
    r2 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r4) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r2)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)((_frame + 948));
    if (fZ) goto L081e223a;
L081e21f6:
    if (r1 == 0) goto L081e223a;
L081e21f8:
    *(volatile uint32_t *)((_frame + 936)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r5;
    r1 = 0x06018577u;
    *(volatile uint32_t *)((_frame + 928)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 928)) + 4) = r2;
    r3 = r4;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081e2206:
    r0 = 0x08338E80u;
    r0 = ext_08309e10(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000024u;
    r0 = ext_081e303c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 947));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + (r3 << 2)));
    r0 = r10;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24));
    r1 = r5;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 964));
    r0 = ext_081e3040(r0, r1, r2, r3);
L081e2228:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L081e222e:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081e21ce;
L081e223a:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    { uint64_t _s = (uint64_t)(r2) + (r1);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r0) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r7)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081e2252;
L081e2242:
    *(volatile uint32_t *)((_frame + 928)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 928)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 936)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r5;
    r3 = r4;
    r1 = 0x060185FAu;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081e2206;
L081e2252:
    { int64_t _d = (int64_t)(r0) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r5)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081e226c;
L081e2256:
    *(volatile uint32_t *)((_frame + 936)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r5;
    r1 = 0x06018687u;
    *(volatile uint32_t *)((_frame + 928)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 928)) + 4) = r2;
    r3 = r4;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081e2264:
    r0 = 0x08338E80u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081e2228;
L081e226c:
    r0 = (r2 | r1);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e2280;
L081e2272:
    *(volatile uint32_t *)((_frame + 936)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r5;
    *(volatile uint32_t *)((_frame + 928)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 928)) + 4) = r1;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0601870Du;
    goto L081e2264;
L081e2280:
    if (r2 == 0) goto L081e22a2;
L081e2282:
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000024u;
    r0 = ext_081e303c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 947));
    r1 = *(volatile uint32_t *)((_frame + 948));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + (r3 << 2)));
    r0 = r10;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24));
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 948));
    r0 = *(volatile uint32_t *)((_frame + 964));
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r0 = ext_081e3040(r0, r1, r2, r3);
L081e22a2:
    r2 = *(volatile uint32_t *)((_frame + 952));
    r3 = *(volatile uint32_t *)((_frame + 960));
    r1 = *(volatile uint32_t *)((_frame + 948));
    if (r2 != 0) goto L081e22be;
L081e22aa:
    *(volatile uint32_t *)((_frame + 936)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r5;
    *(volatile uint32_t *)((_frame + 928)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 928)) + 4) = r2;
    r1 = 0x06018769u;
    r0 = 0x08338E80u;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081e2184;
L081e22be:
    r7 = (r3 >> 8) & 0x000000FFu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    r1 = r1 + r8;
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    }
    if (fC) {
        r1 = r1 - r3;
    }
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r0;
    r0 = r7;
    r0 = ext_081e1fec(r0, r1, r2, r3);
    if (r0 == 0) goto L081e2322;
L081e22dc:
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000024u;
    r0 = ext_081e303c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 947));
    r1 = *(volatile uint32_t *)((_frame + 952));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + (r3 << 2)));
    r0 = r10;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24));
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 964));
    r0 = ext_081e3040(r0, r1, r2, r3);
    r3 = 0x1422F844u;
    r2 = 0x00000068u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r2 * r7 + r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 96));
    if (r3 == 0) goto L081e231c;
L081e2304:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 80));
    if (r3 == 0) goto L081e231c;
L081e2308:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e231c;
L081e230e:
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 80));
    r2 = *(volatile uint32_t *)((_frame + 952));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 84));
    r0 = *(volatile uint32_t *)((_frame + 960));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r8)(r0, r1, r2, r3);
L081e231c:
    r3 = *(volatile uint32_t *)((_frame + 952));
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L081e2184;
L081e2322:
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000024u;
    r0 = ext_081e303c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 947));
    r1 = *(volatile uint32_t *)((_frame + 952));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + (r3 << 2)));
    r0 = r10;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24));
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 964));
    r0 = ext_081e3040(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r1 = 0x060187C8u;
    r0 = 0x08338E80u;
    r3 = r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L081e231c;
L081e2350:
    r2 = *(volatile uint8_t *)((_frame + 947));
    r3 = 0x0830E3A8u;
    r9 = 0x06018822u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r2 << 2)));
    r8 = 0x08338E80u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 52));
    r2 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000024u;
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    r0 = r0 & 0xFFu;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r10 = r9 + 0x00000140u;
L081e2370:
    r3 = *(volatile uint32_t *)((_frame + 964));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e2228;
L081e2378:
    r2 = *(volatile uint32_t *)((_frame + 956));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 32));
    *(volatile uint32_t *)((_frame + 968)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 36));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000018u;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000014u;
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000028u;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000020u;
    *(volatile uint32_t *)((_frame + 976)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r5;
    *(volatile uint32_t *)((_frame + 948)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 948)) + 4) = r5;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r7)(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 948));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 964));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 956));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4;
    r1 = r9;
    r0 = r8;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 948));
    r3 = *(volatile uint32_t *)((uint8_t *)((_frame + 948)) + 4);
    r1 = *(volatile uint32_t *)((_frame + 964));
    { uint64_t _s = (uint64_t)(r3) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081e23d0;
L081e23c4:
    r1 = 0x0601889Du;
    r2 = r5;
L081e23c8:
    r0 = 0x08338E80u;
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L081e2228;
L081e23d0:
    r2 = (r3 | r0);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e2414;
L081e23d6:
    r1 = 0x060188E2u;
    goto L081e23c8;
L081e2414:
    r7 = *(volatile uint32_t *)((_frame + 956));
    { int64_t _d = (int64_t)(r1) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r0)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r7 = r7 + r0;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r1;
    if (r3 != 0) goto L081e242a;
L081e241e:
    r1 = 0x06018921u;
    r2 = r3;
    r0 = r8;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081e2370;
L081e242a:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081e247a;
L081e242e:
    r5 = *(volatile uint8_t *)((_frame + 961));
    r2 = r3;
    r1 = r7;
    r0 = r5;
    r0 = ext_081e20a0(r0, r1, r2, r3);
    r2 = r0;
    if (r0 == 0) goto L081e2470;
L081e2440:
    r0 = 0x1422F844u;
    r3 = 0x00000068u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r3 * r5 + r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 96));
    if (r3 == 0) goto L081e2462;
L081e244c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 80));
    if (r3 == 0) goto L081e2462;
L081e2450:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e2462;
L081e2456:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 80));
    r2 = *(volatile uint32_t *)((_frame + 952));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 84));
    r0 = *(volatile uint32_t *)((_frame + 960));
    r1 = 0x00000007u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r5)(r0, r1, r2, r3);
L081e2462:
    r2 = *(volatile uint32_t *)((_frame + 952));
    r3 = *(volatile uint32_t *)((_frame + 964));
    r7 = r7 + r2;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r7;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    goto L081e2370;
L081e2470:
    r1 = r10;
    r0 = r8;
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L081e2462;
L081e247a:
    r1 = 0x060189A3u;
    r2 = r5;
    goto L081e23c8;
L081e2480:
    r3 = r8 * r6 + r7;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 100));
    { int64_t _d = (int64_t)(r2) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r4)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e24ae;
L081e248c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 96));
    if (r2 == 0) goto L081e24ae;
L081e2490:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80));
    if (r2 == 0) goto L081e24ae;
L081e2494:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 100));
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 84));
    r0 = (r0 | sh_lsl(r6, 8u));
    r0 = (r0 | r9);
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r0;
    r2 = r5;
    r1 = 0x00000005u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r10)(r0, r1, r2, r3);
L081e24ae:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
L081e24b0:
    { int64_t _d = (int64_t)(r6) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000014u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e2480;
L081e24b4:
    goto L081e2228;
L081e24b6:
    r7 = 0x1422F844u;
    r9 = 0x55AA0000u;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x00000068u;
    goto L081e24b0;
L081e24c4:
    r3 = r8 * r6 + r7;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 100));
    { int64_t _d = (int64_t)(r2) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r4)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e24f2;
L081e24d0:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 96));
    if (r2 == 0) goto L081e24f2;
L081e24d4:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80));
    if (r2 == 0) goto L081e24f2;
L081e24d8:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 100));
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 84));
    r0 = (r0 | sh_lsl(r6, 8u));
    r0 = (r0 | r9);
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r0;
    r2 = r5;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r10)(r0, r1, r2, r3);
L081e24f2:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
L081e24f4:
    { int64_t _d = (int64_t)(r6) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000014u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e24c4;
L081e24f8:
    goto L081e2228;
L081e24fa:
    r7 = 0x1422F844u;
    r9 = 0x55AA0000u;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x00000068u;
    goto L081e24f4;
L081e2508:
    r3 = r8 * r6 + r7;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 100));
    { int64_t _d = (int64_t)(r2) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r4)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e2536;
L081e2514:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 96));
    if (r2 == 0) goto L081e2536;
L081e2518:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80));
    if (r2 == 0) goto L081e2536;
L081e251c:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 100));
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 84));
    r0 = (r0 | sh_lsl(r6, 8u));
    r0 = (r0 | r9);
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r0;
    r2 = r5;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r10)(r0, r1, r2, r3);
L081e2536:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
L081e2538:
    { int64_t _d = (int64_t)(r6) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000014u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e2508;
L081e253c:
    goto L081e2228;
L081e253e:
    r7 = 0x1422F844u;
    r9 = 0x55AA0000u;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x00000068u;
    goto L081e2538;
L081e254c:
    r3 = r8 * r6 + r7;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 100));
    { int64_t _d = (int64_t)(r2) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r4)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e257a;
L081e2558:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 96));
    if (r2 == 0) goto L081e257a;
L081e255c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80));
    if (r2 == 0) goto L081e257a;
L081e2560:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 100));
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 84));
    r0 = (r0 | sh_lsl(r6, 8u));
    r0 = (r0 | r9);
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r0;
    r2 = r5;
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r10)(r0, r1, r2, r3);
L081e257a:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
L081e257c:
    { int64_t _d = (int64_t)(r6) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000014u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e254c;
L081e2580:
    goto L081e2228;
L081e2582:
    r7 = 0x1422F844u;
    r9 = 0x55AA0000u;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x00000068u;
    goto L081e257c;
L081e2590:
    r3 = r8 * r6 + r7;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 100));
    { int64_t _d = (int64_t)(r2) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r4)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e25c8;
L081e259c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 96));
    if (r2 == 0) goto L081e25c8;
L081e25a0:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 88));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e25c8;
L081e25a6:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80));
    if (r2 == 0) goto L081e25c8;
L081e25aa:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 88)) = (uint32_t)r2;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 100));
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 84));
    r0 = (r0 | sh_lsl(r6, 8u));
    r0 = (r0 | r9);
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r0;
    r2 = r5;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r10)(r0, r1, r2, r3);
L081e25c8:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
L081e25ca:
    { int64_t _d = (int64_t)(r6) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000014u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e2590;
L081e25ce:
    goto L081e2228;
L081e25d0:
    r7 = 0x1422F844u;
    r9 = 0x55AA0000u;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x00000068u;
    goto L081e25ca;
L081e25de:
    r3 = r8 * r6 + r7;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 100));
    { int64_t _d = (int64_t)(r2) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r4)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e260c;
L081e25ea:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 96));
    if (r2 == 0) goto L081e260c;
L081e25ee:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80));
    if (r2 == 0) goto L081e260c;
L081e25f2:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 100));
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 84));
    r0 = (r0 | sh_lsl(r6, 8u));
    r0 = (r0 | r9);
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r0;
    r2 = r5;
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r10)(r0, r1, r2, r3);
L081e260c:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
L081e260e:
    { int64_t _d = (int64_t)(r6) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000014u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e25de;
L081e2612:
    goto L081e2228;
L081e2614:
    r7 = 0x1422F844u;
    r9 = 0x55AA0000u;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x00000068u;
    goto L081e260e;
L081e2622:
    r1 = 0x060189E9u;
    r2 = 0x0221u;
    r0 = r1 + 0x0000002Cu;
    r0 = ext_08267e20(r0, r1, r2, r3);
    goto L081e2228;
    return r0;
}
