/*
 * app_fn_082824b0 -- S865 stock function at 0x082824b0 (ledger extent 696 bytes).
 *
 * C conversion (Task EE, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule, at the proven-reachable set (the
 * 0x08273894 / 0x081ca3b2 precedent). Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte identity.
 * Proof (verify_ee.py, 2026-12-15): span 696; standard seeded
 * differential PASS (128 cases, 127 completed, 1 skipped); generic
 * directed corpora 148+96 compared, zero failures; bespoke corpus 1
 * hand-built steering case, zero failures; block coverage 40/41.
 * The one uncovered block, 0x08282624, is proven unreachable: it is
 * the fall-through between the paired branches at 0x0828261a
 * (cmp r3, r2; bhs -> 0x08282690; blo -> 0x08282634); the two
 * conditions partition every possible value, so control can never
 * fall through to 0x08282624. It is a compiler-dead assert remnant
 * (under the steered heap state -- level byte 0x142416F8 == 4, the
 * DZ-identified gate -- the live path 2568/265a/26b8/26d0/26f4/2702
 * is covered by the bespoke case). The bespoke case pokes the
 * function's own literal slots (heap-base pointer variable, level
 * byte address 0x142416F8) -- the same values the stock data segment
 * supplies on hardware.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829688c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082968cc(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_082824b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082824b0;
L082824b0:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(volatile uint32_t *)((_frame + 972)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r3;
    r5 = r0;
    r8 = r1;
    if (r1 != 0) goto L082824d0;
L082824c0:
    r2 = 0x060DEFD3u;
    r3 = 0x0223u;
    r1 = r2 + 0x00000045u;
    r0 = r8;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082824d0:
    r6 = 0x142416FCu;
    r3 = 0x142418A8u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r5 << 2)));
    r7 = 0x142416F8u;
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = r1 + sh_lsl(r5, 2u);
    }
    if (fZ) {
        r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 40));
        r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r1 + 40)) + 4);
    }
    r4 = r8 - r4;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    }
    if (!fZ) {
        r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 12));
    }
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r1;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r1 = *(volatile uint32_t *)((_frame + 964));
    r3 = (r0 & ~0xC0000000u);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = r1 + r11;
    { int64_t _d = (int64_t)(r2) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000004u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r4 + r3;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r1;
    if (!fZ) goto L0828253c;
L08282510:
    r2 = 0x142416F4u;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 2));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r9;
    if (fZ) goto L08282568;
L0828251e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    *(volatile uint32_t *)((_frame + 948)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 948)) + 4) = r3;
    r3 = *(volatile uint32_t *)((_frame + 976));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 936)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r3;
L0828252e:
    r1 = 0x060298E2u;
    r0 = 0x0830F7ACu;
    r3 = r8;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    goto L0828256e;
L0828253c:
    r1 = 0x142416F4u;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = r9;
    r0 = ext_08283808(r0, r1, r2, r3);
    r10 = 0x00000000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4));
    r3 = *(volatile uint32_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08282748;
L08282556:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    *(volatile uint32_t *)((_frame + 948)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 948)) + 4) = r3;
    r3 = *(volatile uint32_t *)((_frame + 976));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 936)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r3;
    goto L0828252e;
L08282568:
    r2 = sh_lsr(r0, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828251e;
L0828256e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4));
    r3 = sh_lsr(r3, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08282588;
L08282578:
    r2 = 0x060DF01Cu;
    r3 = 0x0242u;
    r1 = r2 + 0x00000045u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08282588:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4));
    r2 = *(volatile uint32_t *)((_frame + 968));
    r3 = (r3 & ~0xC0000000u);
    r3 = r3 + r4;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082825a8;
L08282598:
    r2 = 0x060DF095u;
    r3 = 0x0243u;
    r1 = r2 + 0x00000045u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082825a8:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r2) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000004u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08282752;
L082825b0:
    r3 = 0x142416F4u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 2));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082825cc;
L082825bc:
    r2 = 0x060DF11Bu;
    r3 = 0x0246u;
    r1 = r2 + 0x00000045u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082825cc:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + -4));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082825e8;
L082825d8:
    r2 = 0x060DF19Du;
    r3 = 0x00000248u;
L082825de:
    r1 = r2 + 0x00000045u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082825e8:
    r0 = ext_0829688c(r0, r1, r2, r3);
    if (r5 != 0) goto L08282600;
L082825ee:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 52));
    r2 = (r2 & ~0xC0000000u);
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 + r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 52)) = (uint32_t)r3;
L08282600:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4));
    r9 = (r3 & ~0xC0000000u);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4)) = (uint32_t)r9;
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08282732;
L08282614:
    r2 = *(volatile uint32_t *)((_frame + 968));
    r3 = r4 + r9;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r4 - 0x00000004u;
    if (fC) goto L08282690;
L08282622:
    if (!fC) goto L08282634;
L08282624:
    r2 = 0x060DF2A3u;
    r3 = 0x0259u;
    r1 = r2 + 0x00000045u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08282634:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + r9));
    r0 = sh_lsr(r1, 0x0000001Eu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L08282690;
L0828263c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4));
    r3 = (r2 & ~0xC0000000u);
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = (r1 & ~0xC0000000u);
    r3 = r3 + r1;
    r2 = *(volatile uint32_t *)((_frame + 964));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4)) = (uint32_t)r3;
    r3 = (r3 & ~0xC0000000u);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08282668;
L0828265a:
    r2 = 0x060DF313u;
    r3 = 0x025Eu;
    r1 = r2 + 0x00000045u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08282668:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = (r2 & ~0xC0000000u);
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r4) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + r3)) = (uint16_t)r2;
    r3 = 0x142416F4u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = r3 + sh_lsl(r5, 2u);
    }
    if (fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 48)) = (uint32_t)r8;
    }
    if (!fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint32_t)r8;
    }
L08282690:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = r8 - r11;
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08282732;
L0828269c:
    r3 = r8 - r3;
    r9 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r9 = 0xFF00FF00u - r9;
    r9 = r9 + 0x00FF0000u;
    r9 = r9 + 0x000000FCu;
    r10 = r8 + r9;
    { int64_t _d = (int64_t)(r11) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (r10)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082826c8;
L082826b8:
    r2 = 0x060DF382u;
    r3 = 0x00000270u;
    r1 = r2 + 0x00000045u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082826c8:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + r9));
    r0 = sh_lsr(r2, 0x0000001Eu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L08282732;
L082826d0:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4));
    r3 = (r3 & ~0xC0000000u);
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 + r2;
    r3 = (r3 & ~0xC0000000u);
    r2 = (r2 & 0xC0000000u);
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)((_frame + 964));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + r9)) = (uint32_t)r3;
    r3 = (r3 & ~0xC0000000u);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08282702;
L082826f4:
    r2 = 0x060DF3EEu;
    r3 = 0x0275u;
    r1 = r2 + 0x00000045u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08282702:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + r9));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r1 = (r2 & ~0xC0000000u);
    r3 = 0x00000004u - r3;
    r3 = r3 + r1;
    r1 = r10 + r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + r3)) = (uint16_t)r2;
    r3 = 0x142416F4u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = r3 + sh_lsl(r5, 2u);
    }
    if (fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 48)) = (uint32_t)r10;
    }
    if (!fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint32_t)r10;
    }
L08282732:
    r0 = ext_082968cc(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r5 = r0 + sh_lsl(r5, 2u);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 64));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 64)) = (uint32_t)r3;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08282748:
    r1 = sh_lsr(r2, 0x0000001Eu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08282556;
L08282750:
    goto L0828256e;
L08282752:
    r1 = 0x142416F4u;
    r0 = r9;
    r0 = ext_08283808(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082825e8;
L08282760:
    r2 = 0x060DF21Fu;
    r3 = 0x024Au;
    goto L082825de;
    return r0;
}
