/*
 * ll_fn_082b3600 -- S865 stock function at 0x082b3600 (ledger extent 610 bytes).
 *
 * C conversion (Task EJ, 2026-12-16) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, 2026-12-16): span 610; standard seeded differential PASS (122 cases compared of 128; the original does not complete in the rest at the applied cap); generic directed corpora 148+96 compared, zero failures; bespoke corpus 16 cases (12 carried from the Task EI corpus + 4 hand-built), zero failures; block coverage 49/49. Task EI figure was 39/49: all 10 residual blocks sit in the type-0x1b message arm -- a message with [M] == 1 (TBH case 1, table read from the image) and [M+1] == 0x1b reaches 0x082b3734. The state object is the RAM global at 0x14242404 (literal at 0x082b3864), poked to a formed scratch state ([state+0xe0] a formed pointer, so the re-dispatched type-4 arm exits cleanly). ext_082d2bc8 returns a scratch handle H2; ext_082d2ac4 returning a second handle takes the 0x082b3756 / 0x082b3762 arm, returning 0 takes the 0x082d376c arithmetic arm, whose three outcomes are formed by ([state+0x94], [H2+2]) = (4, 4) -> 0x082b37c0, (2, 4) -> 0x082b3792, (2, 5) -> 0x082b37c4.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829d5d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829d61e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082af598(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b00aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b00cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b2f18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2ac4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2bc8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d31c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d32dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083090a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a0f0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t ll_fn_082b3600(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082b3600;
L082b3600:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x14242404u;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r5 = r0;
    r7 = r4 + 0x0000020Cu;
    r8 = 0x00000001u;
    r9 = 0x00000005u;
L082b3616:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082b3854;
L082b361e:
    switch (r3) {
    case 0: goto L082b362e;
    case 1: goto L082b369a;
    case 2: goto L082b37ca;
    case 3: goto L082b37da;
    case 4: goto L082b37ee;
    case 5: goto L082b3810;
    default: return r0; }
L082b362e:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b3676;
L082b3634:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 159));
    r2 = sh_lsl(r3, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082b3676;
L082b363c:
    r5 = r4 + 0x00000190u;
    r0 = r5;
    r0 = ext_082af598(r0, r1, r2, r3);
    if (r0 != 0) goto L082b365e;
L082b3648:
    r1 = 0x0000001Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_082af598(r0, r1, r2, r3);
    if (r0 != 0) goto L082b365e;
L082b3652:
    r1 = 0x0832FCB4u;
    r0 = 0x0832E881u;
    r2 = 0x0369u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082b365e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829d5d4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b3850;
L082b366e:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082b3670:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082b3676:
    r3 = 0x00000038u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4 + 0x000000E0u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_082b00aa(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b366e;
L082b3688:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r2 = 0x00000038u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082665c0(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r8;
    goto L082b3616;
L082b369a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b372a;
L082b36a0:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x2013u;
    r0 = r0 + 0x00000190u;
    r0 = ext_082d2ac4(r0, r1, r2, r3);
    r10 = r0;
    if (r0 == 0) goto L082b372a;
L082b36b2:
    r11 = r4 + 0x00000190u;
L082b36b6:
    r1 = 0x0000001Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r11;
    r0 = ext_082d2bc8(r0, r1, r2, r3);
    if (r0 != 0) goto L082b371a;
L082b36c0:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829d61e(r0, r1, r2, r3);
    if (r0 == 0) goto L082b3720;
L082b36cc:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r3 = r3 + r10;
    r0 = r10;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 3)) = (uint16_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 11)) = (uint16_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 9)) = (uint16_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 15));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 53)) = (uint16_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 13));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 51)) = (uint16_t)r3;
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    goto L082b3616;
L082b371a:
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082b36b6;
L082b3720:
    r1 = r10;
    r0 = r11;
    r0 = ext_083090a0(r0, r1, r2, r3);
    goto L082b366e;
L082b372a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    { int64_t _d = (int64_t)(r3) - (0x0000001Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b3734;
L082b3730:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b3670;
L082b3734:
    r1 = 0x0000001Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000190u;
    r0 = ext_082d2bc8(r0, r1, r2, r3);
    r10 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b3730;
L082b3744:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x2013u;
    r0 = r0 + 0x00000190u;
    r0 = ext_082d2ac4(r0, r1, r2, r3);
    r1 = r0;
    if (r0 == 0) goto L082b376c;
L082b3756:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = r0 + 0x00000190u;
    r0 = ext_0830a0f0(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082b3762:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    r0 = r10;
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082b3616;
L082b376c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 148));
    r3 = r3 + r10;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r3 = r1 + sh_lsr(r2, 1u);
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (uint32_t)(r2 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r2 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r2);
    r3 = r3 & 0xFFFFu;
    if (r3 != 0) goto L082b37c0;
L082b3786:
    r3 = r1 ? (r2 / r1) : 0;
    r1 = r2 - r1 * r3;
    r1 = r1 & 0xFFFFu;
    if (r1 != 0) goto L082b37c4;
L082b3792:
    r0 = r3 & 0xFFFFu;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082b3796:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r3 = r2 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(r0 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r0 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 3)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 152));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint16_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 150));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint16_t)r2;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b3762;
L082b37c0:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b3796;
L082b37c4:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
    goto L082b3796;
L082b37ca:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r7;
    r0 = ext_082d32dc(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082b37d6:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    goto L082b3730;
L082b37da:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b37d6;
L082b37ee:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    _res = (r3 & 0x00000018u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b3800;
L082b37fa:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r9;
    goto L082b3616;
L082b3800:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829d5d4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b37fa;
L082b380e:
    goto L082b366e;
L082b3810:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r1 != 0) goto L082b3822;
L082b3818:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082b3822;
L082b381e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    if (r3 != 0) goto L082b383e;
L082b3822:
    r0 = r4;
    r0 = ext_082b2f18(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b366e;
L082b382e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    r3 = (r3 & ~0x00000001u) | ((r2 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14)) = (uint8_t)r3;
L082b383e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    if (r3 == 0) goto L082b3850;
L082b3844:
    r2 = r4 + 0x000000E0u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_082b00cc(r0, r1, r2, r3);
L082b3850:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b3670;
L082b3854:
    r1 = 0x0832FCB4u;
    r0 = 0x0832E881u;
    r2 = 0x041Cu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082b3730;
    return r0;
}
