/*
 * app_fn_0826d180 -- S865 stock function at 0x0826d180.
 *
 * C conversion (Task FC, 2026-12-18) -- promoted to C-semantic
 * under the no-assembly rule, under the maintainer's 2026-12-18
 * dead-arm gate. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, full chain, fresh Task FC run,
 * 2026-12-18): standard seeded differential PASS (128 cases); generic directed corpora 148+96 compared, zero failures; bespoke 20 compared, zero failures (Task FA hand cases 9 + Task FC indirect-call case 1 + chain corpora); block coverage 94/95 reachable blocks, the 1 uncovered block proven dead (below). Block 0x0826d60a, the Task FA named ceiling, is covered by the Task FC indirect-call case: entry 0's table callback (0x0826bad5) is intercepted under the FB indirect-call model (vdz.INDIRECT_CALL["0x0826d180"] = 0x0826bad4) and returns 0x03fffff2, the constant the compare at 0x0826d604 actually loads (pool word at 0x0826d6e0, read off the image; Task FA's entry named 0x060417ab, the neighbouring pool word at 0x0826d6e4 -- the FC trace proves the model fires with either value and only 0x03fffff2 reaches the block). The candidate's own function-pointer call passes the mechanism check and follows the same path, compared clean.
 * Gate (maintainer decision, 2026-12-18): all REACHABLE blocks covered + zero failures on the full chain + each uncovered block proven unreachable by its recorded entry-state invariant + the C source reproduces those arms as unreachable code (e.g. guarded by a condition the invariant proves false, with the invariant cited in a comment). Behavioural equivalence argument: the arms never execute in the original; the candidate's reachable behaviour is fully differential-proven; the unreachable C exists for source completeness, not as a behavioural claim.
 * Dead arm (Task FA invariant, adjudication-fa.json): 0x0826d5e6, annotated in place. It executes only when the matched table entry's callback word is zero; the 71-entry table census (table 0x0832bdd0, read off the image) contains no zero callback word.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826de98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826df18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826dfa0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826dfc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826e2a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275274(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827b7bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281f12(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282bac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283370(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296634(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296644(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829688c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082968cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082972d2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082972d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082972dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082972e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082972e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082972ea(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829772c(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_0826d180(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0826d180;
L0826d180:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x06041DB5u;
    r5 = r0;
    r0 = 0x0830F7B1u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r5 != 0) goto L0826d1a4;
L0826d194:
    r2 = 0x060D46EAu;
    r3 = 0x07D9u;
    r1 = r2 + 0x00000046u;
    r0 = r5;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826d1a4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826d1ba;
L0826d1aa:
    r2 = 0x060D475Fu;
    r3 = 0x07DAu;
    r1 = r2 + 0x00000046u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826d1ba:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r0 = ext_08296634(r0, r1, r2, r3);
    if (r0 == 0) goto L0826d1f2;
L0826d1c6:
    r0 = ext_0826dfa0(r0, r1, r2, r3);
    if (r0 != 0) goto L0826d1fa;
L0826d1cc:
    r1 = r5;
    r0 = r6;
    r0 = ext_0826de98(r0, r1, r2, r3);
    if (r0 != 0) goto L0826d23a;
L0826d1d6:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = 0x06041D63u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r6;
    r0 = 0x0830F7B1u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826dfc0(r0, r1, r2, r3);
    r0 = ext_0826df18(r0, r1, r2, r3);
    goto L0826d1fa;
L0826d1f2:
    r0 = ext_08296644(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826d1c6;
L0826d1fa:
    r7 = 0x1424142Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = (r3 & ~0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r8 = 0x00000001u;
    }
    if (!fZ) {
        r8 = 0x00000000u;
    }
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826d28c;
L0826d210:
    { int64_t _d = (int64_t)(r6) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000000Eu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826d28c;
L0826d214:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r3 = 0x0C03u;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r8 = 0x00000000u;
    }
    { int64_t _d = (int64_t)(r6) - (0x000000E4u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x000000E4u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826d224:
    if ((fC && !fZ)) goto L0826d316;
L0826d226:
    { int64_t _d = (int64_t)(r6) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000000Fu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826d430;
L0826d22c:
    if ((fC && !fZ)) goto L0826d300;
L0826d22e:
    { int64_t _d = (int64_t)(r6) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000000Eu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826d364;
L0826d234:
    r3 = *(volatile uint32_t *)((_frame + 972));
    r3 = (r3 | r6);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826d32e;
L0826d23a:
    { int64_t _d = (int64_t)(r6) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000000Eu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826d264;
L0826d23e:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r3 = 0x206Fu;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826d1fa;
L0826d248:
    r3 = r2 + 0x00000246u;
    r3 = r3 & 0xFFFFu;
    { int64_t _d = (int64_t)(r3) - (0x0000001Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0826d25c;
L0826d252:
    r1 = 0x05000001u;
    r3 = r1 >> (r3 & 0xFFu);
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0826d1fa;
L0826d25c:
    r3 = 0xFC1Au;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826d1fa;
L0826d264:
    r3 = r6 - 0x00000012u;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0826d1fa;
L0826d26c:
    r3 = r6 + 0x00000012u;
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0826d1fa;
L0826d276:
    r0 = 0x14241415u;
    r4 = 0x0C000003u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 - 0x00000013u;
    r0 = ext_08281ea4(r0, r1, r2, r3);
L0826d284:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L0826d28c:
    { int64_t _d = (int64_t)(r6) - (0x000000E4u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x000000E4u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826d224;
L0826d290:
    r3 = 0x0830BD78u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r0;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r3 + 7));
    r0 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r3 = (uint32_t)_ea;
    *(volatile uint8_t *)((_frame + 982)) = (uint8_t)r2;
    { uint64_t _s = (uint64_t)(r5) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint16_t *)((_frame + 980)) = (uint16_t)r1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r0;
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r2;
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    *(volatile uint8_t *)((_frame + 990)) = (uint8_t)r3;
    r0 = ext_08283808(r0, r1, r2, r3);
    r2 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826d540;
L0826d2c8:
    r1 = 0x060419E5u;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r0;
    r0 = 0x0830F7B1u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = 0x0C020002u;
    r0 = ext_08282b50(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 964));
    if (r0 == 0) goto L0826d2e4;
L0826d2dc:
    r1 = 0x060419ADu;
    r0 = 0x0830F7B1u;
    r0 = ext_081fc310(r0, r1, r2, r3);
L0826d2e4:
    r0 = ext_082972d2(r0, r1, r2, r3);
    r2 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826d536;
L0826d2f0:
    r0 = ext_082972dc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826d406;
L0826d2fa:
    r0 = ext_082972e4(r0, r1, r2, r3);
    goto L0826d4d0;
L0826d300:
    { int64_t _d = (int64_t)(r6) - (0x00000011u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000011u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826d4c4;
L0826d306:
    { int64_t _d = (int64_t)(r6) - (0x0000003Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000003Eu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826d308:
    if (!fZ) goto L0826d234;
L0826d30a:
    r3 = *(volatile uint32_t *)((_frame + 972));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    goto L0826d234;
L0826d316:
    { int64_t _d = (int64_t)(r6) - (0x000000F5u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x000000F5u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826d592;
L0826d31c:
    if ((fC && !fZ)) goto L0826d35a;
L0826d31e:
    { int64_t _d = (int64_t)(r6) - (0x000000EFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x000000EFu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826d234;
L0826d322:
    r0 = r5;
    r0 = ext_0826e2a8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 972));
    r3 = (r3 | 0x000000EFu);
L0826d32e:
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = 0x0C010000u;
L0826d332:
    r2 = *(volatile uint32_t *)((_frame + 972));
    r9 = (r3 | r2);
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826d5b0;
L0826d340:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = 0x0830F7B1u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r1 = 0x06041D1Cu;
    r3 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r0 = r9;
    r0 = ext_08282b50(r0, r1, r2, r3);
L0826d356:
    r4 = 0x03FFFFF1u;
    goto L0826d284;
L0826d35a:
    { int64_t _d = (int64_t)(r6) - (0x000000FEu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x000000FEu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826d4d4;
L0826d360:
    { int64_t _d = (int64_t)(r6) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x000000FFu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826d308;
L0826d364:
    r10 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r3 = *(volatile uint32_t *)((_frame + 972));
    r3 = (r3 | r10);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = 0x14241518u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 14));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r3;
    if (!fZ) goto L0826d38c;
L0826d37e:
    r1 = 0x06041CE8u;
    r0 = 0x0830F7B1u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = ext_08283370(r0, r1, r2, r3);
L0826d38c:
    r3 = 0xFCC0u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r10) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r3)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 14)) = (uint16_t)r4;
    if (!fZ) goto L0826d422;
L0826d39a:
    r0 = ext_082972d8(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r0;
    r0 = ext_082972d2(r0, r1, r2, r3);
    r5 = r0;
    r0 = ext_082972dc(r0, r1, r2, r3);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 952)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r0;
    r3 = *(volatile uint32_t *)((_frame + 964));
    r1 = 0x06041C92u;
    r0 = 0x0830F7B1u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = 0x0C020001u;
    r0 = ext_08282b50(r0, r1, r2, r3);
    r2 = r0;
    if (r0 == 0) goto L0826d40c;
L0826d3c4:
    r1 = 0x06041C59u;
    r2 = r4;
L0826d3c8:
    r0 = 0x0830F7B1u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = ext_082972d2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0826d416;
L0826d3d6:
    r0 = ext_082972dc(r0, r1, r2, r3);
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (r0 == 0) goto L0826d410;
L0826d3e0:
    r3 = 0xFCC1u;
    r2 = r5;
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000020u;
    *(volatile uint16_t *)((_frame + 984)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 986)) = (uint8_t)r5;
    *(volatile uint8_t *)((_frame + 987)) = (uint8_t)r5;
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r5;
    *(volatile uint8_t *)((_frame + 989)) = (uint8_t)r5;
    *(volatile uint8_t *)((_frame + 990)) = (uint8_t)r5;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
L0826d406:
    r0 = ext_082972e6(r0, r1, r2, r3);
    goto L0826d4d0;
L0826d40c:
    r1 = 0x06041C25u;
    goto L0826d3c8;
L0826d410:
    r0 = ext_082972e4(r0, r1, r2, r3);
    goto L0826d284;
L0826d416:
    r1 = 0x06041BDCu;
    r2 = r0;
L0826d41a:
    r0 = 0x0830F7B1u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    goto L0826d284;
L0826d422:
    r3 = 0xFCC1u;
    { int64_t _d = (int64_t)(r10) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r3)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826d458;
L0826d42a:
    r1 = 0x06041B8Bu;
    r2 = r4;
    goto L0826d41a;
L0826d430:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r3 = *(volatile uint32_t *)((_frame + 972));
    r4 = 0x14241518u;
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826d454;
L0826d446:
    r1 = 0x06041B57u;
    r0 = 0x0830F7B1u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = ext_08283370(r0, r1, r2, r3);
L0826d454:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14)) = (uint16_t)r3;
L0826d458:
    r3 = 0x0C000000u;
    goto L0826d332;
L0826d4c4:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r0 = ext_08275274(r0, r1, r2, r3);
    r0 = ext_0827b7bc(r0, r1, r2, r3);
L0826d4d0:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826d284;
L0826d4d4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    r1 = 0x06041B07u;
    r0 = 0x0830F7B1u;
    r7 = 0x06041A2Fu;
    r8 = 0x0830F7B1u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r1 = 0x06041ADEu;
    r0 = 0x0830F7B1u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = 0x06041AB5u;
    r0 = 0x0830F7B1u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r1 = 0x06041A8Cu;
    r0 = 0x0830F7B1u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r1 = 0x06041A5Du;
    r0 = 0x0830F7B1u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r6 = ~0x00000006u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000007u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000007u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r6) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r5)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
L0826d51e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    { uint64_t _s = (uint64_t)(r6) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L0826d4d0;
L0826d526:
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r4 = (uint32_t)_ea;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = r8;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    goto L0826d51e;
L0826d536:
    r1 = 0x06041964u;
L0826d538:
    r0 = 0x0830F7B1u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    goto L0826d4d0;
L0826d540:
    r2 = *(volatile uint8_t *)((_frame + 984));
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000020u;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = r5;
    r0 = ext_08283808(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L0826d58c;
L0826d552:
    r1 = 0x0604191Bu;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r0;
    r0 = 0x0830F7B1u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = 0x0C020001u;
    r0 = ext_08282b50(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 964));
    if (r0 == 0) goto L0826d56e;
L0826d566:
    r1 = 0x060418E3u;
    r0 = 0x0830F7B1u;
    r0 = ext_081fc310(r0, r1, r2, r3);
L0826d56e:
    r0 = 0x0C020000u;
    r0 = ext_08282b50(r0, r1, r2, r3);
    if (r0 == 0) goto L0826d580;
L0826d576:
    r1 = 0x060418ABu;
    r0 = 0x0830F7B1u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
L0826d580:
    r3 = 0x14241405u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r0 = ext_082972ea(r0, r1, r2, r3);
    goto L0826d4d0;
L0826d58c:
    r1 = 0x06041869u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826d538;
L0826d592:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000041u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x1424152Cu;
    *(volatile uint8_t *)((_frame + 990)) = (uint8_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000020u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r4;
    r0 = ext_08283798(r0, r1, r2, r3);
    r0 = ext_0829772c(r0, r1, r2, r3);
    goto L0826d284;
L0826d5b0:
    r1 = r5;
    r0 = r9;
    r0 = ext_08282bac(r0, r1, r2, r3);
    r3 = 0x04000002u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (!fZ) goto L0826d640;
L0826d5c0:
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0604181Eu;
    r0 = 0x0830F7B1u;
    r4 = 0x0832BDD0u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 972));
    r3 = 0x00000048u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826d5d2:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if (fZ) goto L0826d5dc;
L0826d5d6:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826d62e;
L0826d5dc:
    r3 = 0x0832C008u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826d632;
L0826d5e2:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    if (r0 != 0) goto L0826d5f4;
    /* UNREACHABLE ARM -- block 0x0826d5e6: executes only
     * when the matched table entry's callback word is
     * zero; the 71-entry table census (0x0832bdd0, read
     * off the image) contains no zero callback word
     * (Task FA invariant). Reproduced for source
     * completeness under the 2026-12-18 dead-arm gate. */
L0826d5e6:
    r2 = 0x060D47C6u;
    r3 = 0x08E2u;
    r1 = r2 + 0x00000046u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826d5f4:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = r5;
    r1 = r9;
    r0 = r2;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r4)(r0, r1, r2, r3);
    r4 = r0;
L0826d602:
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826d284;
L0826d60a:
    r1 = 0x060417ABu;
    r0 = 0x0830F7B1u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_0829688c(r0, r1, r2, r3);
    r3 = 0x142416FCu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 - 0x00000013u;
    { uint64_t _s = (uint64_t)(r0) + (0x00000020u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000020u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08281ea4(r0, r1, r2, r3);
    r0 = ext_082968cc(r0, r1, r2, r3);
    goto L0826d284;
L0826d62e:
    { uint64_t _s = (uint64_t)(r4) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L0826d5d2;
L0826d632:
    r1 = 0x060417E2u;
    r0 = 0x0830F7B1u;
    r3 = r6;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    goto L0826d356;
L0826d640:
    r1 = 0x0826B9D5u;
    r0 = 0x14241401u;
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r0 = ext_08281f12(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826d602;
L0826d650:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    *(volatile uint16_t *)((_frame + 984)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 14));
    *(volatile uint8_t *)((_frame + 986)) = (uint8_t)r2;
    r2 = r0 + 0x0000000Fu;
    *(volatile uint32_t *)((_frame + 987)) = (uint32_t)r2;
    r3 = r3 & 0xFFFFu;
    r1 = 0x06040DECu;
    r0 = 0x0830F7B1u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000020u;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r2 = 0x0832BDA7u;
    r3 = 0x08F4u;
    r1 = r6;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    goto L0826d602;
    return r0;
}
