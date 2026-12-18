/*
 * app_fn_081ffbf0 -- S865 stock function at 0x081ffbf0.
 *
 * C conversion (Task EY, 2026-12-18) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, full chain, 2026-12-18): standard seeded differential PASS; generic directed corpora 148+96 compared, zero failures; bespoke 21 compared, zero failures (18 prior bespoke cases + 3 hand clones); block coverage 63/63.
 * The record sat at 55/63 through Task ES (+24 from its bespoke chain there). The eight residual blocks are two gate clusters, closed by clones of bespoke case 91081 in verify_ej.py (HAND 0x081ffbf0): the node-walk byte-compare arms (0x081ffe8c/98/9c + loop-back 0x081ffeae) need the ext_081fecdc call at 0x081ffea6 modelled to 0 -- unmodelled, its stub return took the exit at 0x081ffe36; the state cluster (0x081ffda0/a6, 0x081ffdb6/b8) sits behind entry-argument identity gates (sb = entry r3, r5 = entry r0, r7 = entry r2, each written once): da0/da6 need r0 == 0x13 with r3 == 0x03fffff1 (the literal compared at 0x081ffd96), while db6/db8 are behind the other branch into the shared tail block (the 0x081ffed4 exit joins 0x081ffdaa directly) where the gate is r3 == 0x44 with r2 == 0 -- mutually exclusive r3 values, hence separate clones. The walk clone keeps the base case number: it is the runner seed, and the walk reads its list head from seeded RAM (renumbering changed the seeded environment and the walk never reached the compare -- the EX seed-fidelity class, on the case-number axis).
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081febb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fecdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fed7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fef84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff8f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08201174(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082011a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082011d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08201eec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820204c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f768(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f770(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08252344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_081ffbf0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ffbf0;
L081ffbf0:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r9 = r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 2));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 3));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 5));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 932)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 932)) + 4) = r3;
    r6 = r1;
    r3 = r0;
    r1 = 0x06060472u;
    r5 = r0;
    r7 = r2;
    r0 = 0x08338C50u;
    r2 = 0x00000009u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = r6;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L081ffc42;
L081ffc32:
    r2 = r0;
    r1 = 0x06060501u;
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
L081ffc3c:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ffc42:
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r10 = r4 + 0x0000000Cu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    *(volatile uint8_t *)((_frame + 978)) = (uint8_t)r3;
    *(volatile uint8_t *)((_frame + 979)) = (uint8_t)r3;
    r1 = 0x14231F45u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r9;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 != 0) goto L081ffc74;
L081ffc6e:
    r0 = 0x88040005u;
    r0 = ext_082011a4(r0, r1, r2, r3);
L081ffc74:
    r0 = ext_08221b84(r0, r1, r2, r3);
    r1 = 0x0606054Au;
    r3 = r0;
    r8 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081febb0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffe18;
L081ffc92:
    { int64_t _d = (int64_t)(r7) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000003u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffcda;
L081ffc96:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsl(r3, r5);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 | r3);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r2 = (r2 & ~r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r2 = (r2 & ~r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r3 = (r2 & ~r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint32_t)r3;
L081ffcb8:
    r0 = ext_0820204c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffcca;
L081ffcc0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r2 = sh_lsl(r3, 0x0000001Cu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081ffe24;
L081ffcca:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffd8c;
L081ffcce:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3 << (r5 & 0xFFu);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081ffe0a;
L081ffcda:
    if (r7 != 0) goto L081ffd3c;
L081ffcdc:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsl(r3, r5);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 & ~r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r2 = (r2 & ~r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r2 = (r2 & ~r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r3 = (r2 & ~r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint32_t)r3;
L081ffd00:
    { int64_t _d = (int64_t)(r8) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000020u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffd62;
L081ffd06:
    { int64_t _d = (int64_t)(r8) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000010u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffd62;
L081ffd0c:
    r0 = r10;
    r0 = ext_081fecdc(r0, r1, r2, r3);
    if (r0 != 0) goto L081ffd62;
L081ffd14:
    { int64_t _d = (int64_t)(r5) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000010u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffd64;
L081ffd18:
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffd64;
L081ffd1c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x00000100u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffd62;
L081ffd2c:
    r2 = 0x081FED15u;
    r0 = 0x88040009u;
    r3 = r4;
    r1 = 0x0BB8u;
    r0 = ext_082011d4(r0, r1, r2, r3);
    goto L081ffd62;
L081ffd3c:
    { int64_t _d = (int64_t)(r7) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000002u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffdee;
L081ffd40:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsl(r3, r5);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 | r3);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r2 = (r2 & ~r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r2 = (r2 & ~r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r3 = (r2 & ~r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint32_t)r3;
L081ffd62:
    if (r5 == 0) goto L081ffd8c;
L081ffd64:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r2 = *(volatile uint32_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffd8c;
L081ffd6c:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r0 = 0xF8210002u;
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    r0 = ext_08252344(r0, r1, r2, r3);
    r0 = 0xF8210002u;
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    r0 = ext_081ff7fc(r0, r1, r2, r3);
L081ffd8c:
    r0 = r4;
    r0 = ext_081febb0(r0, r1, r2, r3);
    r3 = 0x03FFFFF1u;
    r2 = 0x08200391u;
    { int64_t _d = (int64_t)(r9) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r3)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    if (!fZ) goto L081ffed4;
L081ffda0:
    { int64_t _d = (int64_t)(r5) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000013u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffed4;
L081ffda6:
    r1 = 0x00000258u;
L081ffdaa:
    r0 = 0x88040001u;
    r0 = ext_082011d4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r9) - (0x00000044u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000044u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffdda;
L081ffdb6:
    if (r7 != 0) goto L081ffdda;
L081ffdb8:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = 0x14231F54u;
    r0 = ext_08201174(r0, r1, r2, r3);
    r3 = 0x14231F4Cu;
    r0 = 0x88040004u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r3 = 0x14231F5Cu;
    r1 = 0x000003E8u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = 0x081FFAADu;
    r3 = r7;
    r0 = ext_082011d4(r0, r1, r2, r3);
L081ffdda:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r0 = (r0 | r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r0 = (r0 | r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffc3c;
L081ffde8:
    r0 = ext_08201eec(r0, r1, r2, r3);
    goto L081ffc3c;
L081ffdee:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffe0e;
L081ffdf2:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r3 = r7 << (r5 & 0xFFu);
    r2 = (r2 | r3);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r2 = (r2 & ~r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r3 = (r2 & ~r3);
L081ffe0a:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint32_t)r3;
    goto L081ffd62;
L081ffe0e:
    r1 = 0x06060590u;
    r0 = 0x08338C50u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081ffe18:
    { int64_t _d = (int64_t)(r7) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000003u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffcb8;
L081ffe1e:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffd62;
L081ffe22:
    goto L081ffd00;
L081ffe24:
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffeb0;
L081ffe28:
    { int64_t _d = (int64_t)(r8) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000040u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffeb0;
L081ffe2e:
    r3 = 0x14231F50u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
L081ffe34:
    if (r0 != 0) goto L081ffe76;
L081ffe36:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r10;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000020u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = 0x00000100u;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000020u;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r0 = ext_081ff8f0(r0, r1, r2, r3);
L081ffe4c:
    r0 = r6;
    r8 = 0x00000001u;
    r0 = ext_0821f770(r0, r1, r2, r3);
    r8 = r8 << (r5 & 0xFFu);
    if (r5 == 0) goto L081ffe6c;
L081ffe5c:
    _res = (r0 & r8);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffe6c;
L081ffe62:
    r1 = (r0 | r8);
    r0 = r6;
    r0 = ext_0821f768(r0, r1, r2, r3);
L081ffe6c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r3 = (r3 | r8);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r3;
    goto L081ffd62;
L081ffe76:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 32));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 28));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsl(r3, 0x00000017u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L081ffe88;
L081ffe84:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    goto L081ffe34;
L081ffe88:
    { int64_t _d = (int64_t)(r0) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r4)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffea4;
L081ffe8c:
    r3 = 0x14231F4Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19));
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffe4c;
L081ffe98:
    { int64_t _d = (int64_t)(r1) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x000000FFu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffe4c;
L081ffe9c:
    r0 = r10;
    r0 = ext_081fef84(r0, r1, r2, r3);
    goto L081ffe4c;
L081ffea4:
    { uint64_t _s = (uint64_t)(r0) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_081fecdc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffe36;
L081ffeae:
    goto L081ffe8c;
L081ffeb0:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffd62;
L081ffeb8:
    r3 = 0x14231F4Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19));
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffd62;
L081ffec6:
    { int64_t _d = (int64_t)(r1) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x000000FFu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ffd62;
L081ffecc:
    r0 = r10;
    r0 = ext_081fef84(r0, r1, r2, r3);
    goto L081ffd62;
L081ffed4:
    r1 = 0x0000001Eu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081ffdaa;
    return r0;
}
