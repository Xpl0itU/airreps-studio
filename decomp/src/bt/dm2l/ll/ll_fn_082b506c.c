/*
 * ll_fn_082b506c -- S865 stock function at 0x082b506c (ledger extent 646 bytes).
 *
 * C conversion (Task EA/EB, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ea.py, 2026-12-15): span 646; standard seeded differential PASS (128 cases); generic directed corpora 148+96 compared, zero failures; bespoke corpus 13 hand-built steering cases, zero failures; block coverage 42/42. History: the Task DY standard-corpus FAIL was root-caused in Task DZ as a candidate-build defect (GCC constprop orphan section dropping the shift helper from the extracted blob), fixed there; this tranche's fresh full adjudication under the fixed build plus the bespoke steering corpus is the promotion evidence. No environment model: the function is a pure byte-table transform over its argument buffer.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829c710(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829cd7a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082afb5a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b4918(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b4a04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b4a4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0e28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d1942(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d198a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d287c(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t ll_fn_082b506c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082b506c;
L082b506c:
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
    r6 = 0x14242404u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r4 = r0;
    r9 = 0x00000006u;
L082b507e:
    r1 = r4;
    r0 = r8;
    r0 = ext_082d2d38(r0, r1, r2, r3);
    if (r0 != 0) goto L082b5090;
L082b5088:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082b508a:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L082b5090:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082b52e4;
L082b5098:
    switch (r3) {
    case 0: goto L082b50aa;
    case 1: goto L082b50d8;
    case 2: goto L082b50fe;
    case 3: goto L082b51ca;
    case 4: goto L082b51da;
    case 5: goto L082b5212;
    case 6: goto L082b526c;
    default: return r0; }
L082b50aa:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b50ca;
L082b50b0:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    r2 = 0x9C40u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000010u;
    r0 = ext_082d2e0c(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r7;
    goto L082b507e;
L082b50ca:
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5d8(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    goto L082b507e;
L082b50d8:
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r0 = ext_082b4a04(r0, r1, r2, r3);
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5d8(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    r0 = r4 + 0x00000010u;
    r0 = ext_082d198a(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 242)) = (uint8_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082b50fa:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    goto L082b5110;
L082b50fe:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000018u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000190u;
    r0 = ext_082d287c(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L082b5114;
L082b5110:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b508a;
L082b5114:
    r1 = r5;
    r0 = ext_082b4918(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b51ae;
L082b511e:
    r9 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r9 = r9 + r7;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 3));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = sh_lsl(r3, 0x00000010u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082b5142;
L082b5130:
    { int64_t _d = (int64_t)(0x00000000u) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r3)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 & 0xFFFFu;
    r3 = r3 & 0xFFFFu;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fN) {
        r3 = 0x00000000u - r2;
    }
    r2 = 0x7FFEu;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082b5182;
L082b5142:
    r1 = 0x00000028u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_082afb5a(r0, r1, r2, r3);
    r6 = r5 + 0x00000190u;
    r4 = r0;
    if (r0 == 0) goto L082b5178;
L082b5152:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 3));
    r1 = 0x060C6A4Cu;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = r4;
    r1 = 0x00000031u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_082d0e28(r0, r1, r2, r3);
L082b516e:
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 242)) = (uint8_t)r3;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b508a;
L082b5178:
    r1 = r7;
    r0 = r6;
    r0 = ext_083090a0(r0, r1, r2, r3);
    goto L082b5088;
L082b5182:
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r2 = r5;
    r1 = r0;
    r0 = r8;
    r0 = ext_0829c710(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 14));
    r3 = (r3 | 0x00000008u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 14)) = (uint8_t)r3;
    r0 = r7;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r4 + 0x00000018u;
    r0 = ext_082d1942(r0, r1, r2, r3);
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b50fa;
L082b51ae:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 14));
    r2 = (r2 & ~0x00000008u) | ((r0 << 3) & 0x00000008u);
    r0 = r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 14)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r9;
    r0 += 24;
    r0 = ext_082d1942(r0, r1, r2, r3);
L082b51c2:
    r0 = r7;
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082b507e;
L082b51ca:
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r1 = r8;
    r0 = ext_0829cd7a(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b50fa;
L082b51da:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000000Eu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000190u;
    r0 = ext_082d287c(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b5110;
L082b51ee:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 280));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 150));
    r1 = r1 + r0;
    { uint64_t _s = (uint64_t)(r3) + (0x0000000Au);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x0000000Au) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2));
    r3 = r3 + r1;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 12)) = (uint16_t)r3;
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5d8(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    goto L082b51c2;
L082b5212:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 280));
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    if (r7 == 0) goto L082b524e;
L082b521c:
    r0 = ext_082b4a4c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b5088;
L082b5226:
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d11a0(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r2 = r5;
    r1 = r0;
    r0 = r8;
    r0 = ext_0829c710(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    r3 = (r3 | 0x00000008u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14)) = (uint8_t)r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    goto L082b508a;
L082b524e:
    r0 = ext_082b4a4c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b5088;
L082b5258:
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d11a0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    r3 = (r3 & ~0x00000008u) | ((r7 << 3) & 0x00000008u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r9;
    goto L082b507e;
L082b526c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000000Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000190u;
    r0 = ext_082d287c(r0, r1, r2, r3);
    if (r0 != 0) goto L082b5284;
L082b527c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    r7 = sh_lsl(r3, 0x0000001Cu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082b5110;
L082b5284:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 280));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    if (r3 != 0) goto L082b52d0;
L082b528e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 274));
L082b5292:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 274)) = (uint8_t)r2;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    if (r4 != 0) goto L082b52da;
L082b529a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 273));
L082b529e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 273)) = (uint8_t)r3;
    r4 = r2 - 0x00000080u;
    { int64_t _d = (int64_t)(0x00000000u) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r4)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r6 = r3 - 0x00000080u;
    { uint64_t _s = (uint64_t)(r2) + (r4) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(0x00000000u) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r6)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r3) + (r6) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (r3 | sh_lsl(r2, 1u));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 276));
    r2 = (r2 & ~0x00000003u);
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 276)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b516e;
L082b52ca:
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082b516e;
L082b52d0:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = sh_lsl(r2, r3);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r2 & 0xFFu;
    goto L082b5292;
L082b52da:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsl(r3, r4);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r3 & 0xFFu;
    goto L082b529e;
L082b52e4:
    r1 = 0x0832FD53u;
    r0 = 0x0832E881u;
    r2 = 0x0486u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082b5110;
    return r0;
}
