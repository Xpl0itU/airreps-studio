/*
 * ll_fn_082b613c -- S865 stock function at 0x082b613c.
 *
 * C conversion (Task FB, 2026-12-18) -- promoted to C-semantic
 * under the no-assembly rule, under the maintainer's 2026-12-18
 * dead-arm gate. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, full chain, fresh Task FB run,
 * 2026-12-18): standard seeded differential PASS (79 cases completed, 49 skipped); generic directed corpora 116+49 compared, zero failures; bespoke 1 compared, zero failures (hand case A; hand case B is coverage-only by design -- its original is a periodic rescan that never returns, the EX looping-paths treatment); block coverage 81/87 reachable blocks, the 6 uncovered blocks proven dead (below).
 * Gate (maintainer decision, 2026-12-18): all REACHABLE blocks covered + zero failures on the full chain + each uncovered block proven unreachable by its recorded entry-state invariant + the C source reproduces those arms as unreachable code (e.g. guarded by a condition the invariant proves false, with the invariant cited in a comment). Behavioural equivalence argument: the arms never execute in the original; the candidate's reachable behaviour is fully differential-proven; the unreachable C exists for source completeness, not as a behavioural claim.
 * Dead arms (Task EZ invariant, adjudication-ez.json): 0x082b61f6, 0x082b6200, 0x082b6312, 0x082b632a, 0x082b63da, 0x082b6402, each annotated in place.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b0074(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5f84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5fb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ba8c4(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t ll_fn_082b613c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082b613c;
L082b613c:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 72));
    r4 = r0;
    r2 = (r2 & 0x00000002u);
    if (r7 == 0) goto L082b6154;
L082b614e:
    r7 = r2 ? (uint32_t)__builtin_clz(r2) : 32u;
    r7 = sh_lsr(r7, 0x00000005u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
L082b6154:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 76));
    r7 = r7 & 0xFFu;
    if (r3 == 0) goto L082b6160;
L082b615a:
    r3 = r2 ? (uint32_t)__builtin_clz(r2) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
L082b6160:
    r2 = (r2 | r7);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r3 & 0xFFu;
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r1;
    if (!fZ) goto L082b6176;
L082b616a:
    r1 = 0x0832FD93u;
    r0 = 0x0832E881u;
    r2 = 0x0389u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082b6176:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r5 = (r5 & 0x00000004u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b64b8;
L082b6180:
    r0 = r4;
    r0 = ext_082b5f84(r0, r1, r2, r3);
    r9 = 0x14242404u;
    r10 = *(volatile uint32_t *)((_frame + 972));
    r11 = 0x0832FD93u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r7;
    r6 = r5;
L082b6196:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 | 0x00000004u);
    r2 = sh_lsl(r3, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    if (fN) goto L082b6216;
L082b61a2:
    if (r7 == 0) goto L082b61b4;
L082b61a4:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 72));
    r2 = 0x04E2u;
    r3 = r2 ? (r1 / r2) : 0;
    r3 = r1 - r2 * r3;
    if (r3 != 0) goto L082b61c8;
L082b61b4:
    r3 = *(volatile uint32_t *)((_frame + 972));
    if (r3 == 0) goto L082b61e4;
L082b61b8:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 76));
    r2 = 0x04E2u;
    r3 = r2 ? (r1 / r2) : 0;
    r3 = r1 - r2 * r3;
    if (r3 == 0) goto L082b61e4;
L082b61c8:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2;
    r1 = 0x060C6B3Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 46)) = (uint8_t)r3;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = 0x0832E881u;
    r2 = 0x03AFu;
    r1 = r11;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082b61e4:
    r3 = *(volatile uint32_t *)((_frame + 976));
    r3 = (r3 | r10);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b6276;
L082b61ec:
    { int64_t _d = (int64_t)(r6) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000008u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b61f6;
L082b61f0:
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b6320;
/* UNREACHABLE ARM -- block 0x082b61f6
 * and the sibling dead arms at 0x082b6200, 0x082b6312,
 * 0x082b632a, 0x082b63da, 0x082b6402 (each marked in
 * place below). Invariant (Task EZ, adjudication-
 * ez.json): at every 0x082b61e4 arrival with both
 * phase slots zero, the two phase counters (r6, r5)
 * are equal and <= 7; slot clears preserve counter
 * <= 7, and a counter reaching 8 freezes its slot
 * at 1, so the both-slots-zero join can never
 * present a counter at 8. The dead arms are exactly
 * the arms gated on those impossible states (the
 * counter == 8 tests here, the counter > 7 log arms
 * at 0x082b63da / 0x082b6402, and the log arms at
 * 0x082b6312 / 0x082b632a behind them).
 Reproduced for source completeness under the maintainer's 2026-12-18 dead-arm decision; this arm never executes. */
L082b61f6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 46));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b6312;
/* UNREACHABLE ARM -- block 0x082b6200: dead under the
 * entry-state invariant cited at L082b61f6 above (Task EZ);
 Reproduced for source completeness under the maintainer's 2026-12-18 dead-arm decision; this arm never executes. */
L082b6200:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 72));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 72)) + 4);
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r1 = 0x00000001u;
    }
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r0 = 0x00000001u;
    }
    r0 = ext_082b0074(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 52)) = (uint16_t)r0;
L082b6216:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = sh_lsl(r3, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082b6378;
L082b621e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 46));
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 72));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 76));
    r0 = 0x04E2u;
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    { int64_t _d = (int64_t)(lr_) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (0x00000000u)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b6352;
L082b623c:
    r3 = r3 + r12;
    r1 = r1 + r2;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = r0 ? (r3 / r0) : 0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 47)) = (uint8_t)r3;
L082b624c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 47));
    r0 = r0 ? (r1 / r0) : 0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint8_t)r0;
    if (r3 == 0) goto L082b6264;
L082b625a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b6378;
L082b6264:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r10 = 0x00000001u;
    r6 = r6 & 0xFFu;
    r5 = r5 & 0xFFu;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r10;
    goto L082b6196;
L082b6276:
    r3 = *(volatile uint32_t *)((_frame + 976));
    if (r3 == 0) goto L082b6286;
L082b627a:
    if (r7 == 0) goto L082b6286;
L082b627c:
    r8 = r6 + 0x000003FCu;
    r8 = r8 + r9;
L082b6282:
    { int64_t _d = (int64_t)(r6) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000007u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082b62be;
L082b6286:
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b629a;
L082b628c:
    r3 = *(volatile uint32_t *)((_frame + 972));
    if (r3 == 0) goto L082b629a;
L082b6290:
    r8 = r5 + 0x000003FCu;
    r8 = r8 + r9;
L082b6296:
    { int64_t _d = (int64_t)(r5) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000007u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082b62e8;
L082b629a:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b61e4;
L082b629e:
    r3 = *(volatile uint32_t *)((_frame + 972));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b61e4;
L082b62a4:
    { int64_t _d = (int64_t)(r6) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r5)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b61e4;
L082b62a8:
    /* ittet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r6 = r6 + 0x00000001u;
    }
    if (!fC) {
        r3 = 0x00000001u;
    }
    if (fC) {
        r5 = r5 + 0x00000001u;
    }
    if (!fC) {
        r6 = r6 & 0xFFu;
    }
    /* itee: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    }
    if (fC) {
        r5 = r5 & 0xFFu;
    }
    if (fC) {
        r10 = 0x00000001u;
    }
    goto L082b61e4;
L082b62be:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    r8 += 1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 46));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r1 = 0x04E2u;
    r3 = 0x000000FAu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r2 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    r2 = r1 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 72));
    r0 = ext_082ba8c4(r0, r1, r2, r3);
    if (r0 != 0) goto L082b62e2;
L082b62dc:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r6 = r6 & 0xFFu;
    goto L082b6282;
L082b62e2:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    goto L082b6286;
L082b62e8:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    r8 += 1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 46));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r1 = 0x04E2u;
    r3 = 0x000000FAu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r2 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    r2 = r1 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 76));
    r0 = ext_082ba8c4(r0, r1, r2, r3);
    if (r0 != 0) goto L082b630c;
L082b6306:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = r5 & 0xFFu;
    goto L082b6296;
L082b630c:
    r10 = 0x00000000u;
    goto L082b629a;
/* UNREACHABLE ARM -- block 0x082b6312: dead under the
 * entry-state invariant cited at L082b61f6 above (Task EZ);
 Reproduced for source completeness under the maintainer's 2026-12-18 dead-arm decision; this arm never executes. */
L082b6312:
    r0 = 0x0832E881u;
    r2 = 0x0404u;
    r1 = r11;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082b6216;
L082b6320:
    if (r7 == 0) goto L082b6344;
L082b6322:
    r3 = *(volatile uint32_t *)((_frame + 972));
    if (r3 == 0) goto L082b6336;
L082b6326:
    { int64_t _d = (int64_t)(r6) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r5)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b6336;
/* UNREACHABLE ARM -- block 0x082b632a: dead under the
 * entry-state invariant cited at L082b61f6 above (Task EZ);
 Reproduced for source completeness under the maintainer's 2026-12-18 dead-arm decision; this arm never executes. */
L082b632a:
    r0 = 0x0832E881u;
    r2 = 0x040Au;
    r1 = r11;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082b6336:
    if (r7 == 0) goto L082b6344;
L082b6338:
    r3 = r9 + r6;
L082b633c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1020));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 52)) = (uint16_t)r3;
    goto L082b6216;
L082b6344:
    r3 = *(volatile uint32_t *)((_frame + 972));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b6216;
L082b634c:
    r3 = r9 + r5;
    goto L082b633c;
L082b6352:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = r3 - r12;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = r0 ? (r3 / r0) : 0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 47)) = (uint8_t)r3;
    goto L082b624c;
L082b6378:
    r8 = 0x00000002u;
L082b637c:
    r0 = r4;
    r0 = ext_082b5fb8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b6450;
L082b6386:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082b6450;
L082b638e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 47));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082b6450;
L082b6396:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 47)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082b639e:
    r2 = *(volatile uint32_t *)((_frame + 972));
    if (r2 == 0) goto L082b63bc;
L082b63a2:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082b63bc;
L082b63aa:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r2 = r2 + 0xFFFFFFFFu;
    }
    if ((fC && !fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint8_t)r2;
    }
    if ((fC && !fZ)) {
        r3 = 0x00000001u;
    }
L082b63bc:
    r8 = r8 + 0xFFFFFFFFu;
    r8 = (r8 & 0x000000FFu);
    _res = r8;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b63ca;
L082b63c6:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b637c;
L082b63ca:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b6454;
L082b63ce:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082b6454;
L082b63d6:
    { int64_t _d = (int64_t)(r6) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000007u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082b63e6;
/* UNREACHABLE ARM -- block 0x082b63da: dead under the
 * entry-state invariant cited at L082b61f6 above (Task EZ);
 Reproduced for source completeness under the maintainer's 2026-12-18 dead-arm decision; this arm never executes. */
L082b63da:
    r0 = 0x0832E881u;
    r2 = 0x045Cu;
    r1 = r11;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082b63e6:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r8 = 0x00000001u;
    r6 = r6 & 0xFFu;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r8;
L082b63f2:
    r3 = *(volatile uint32_t *)((_frame + 972));
    if (r3 == 0) goto L082b645a;
L082b63f6:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082b645a;
L082b63fe:
    { int64_t _d = (int64_t)(r5) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000007u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082b640e;
/* UNREACHABLE ARM -- block 0x082b6402: dead under the
 * entry-state invariant cited at L082b61f6 above (Task EZ);
 Reproduced for source completeness under the maintainer's 2026-12-18 dead-arm decision; this arm never executes. */
L082b6402:
    r0 = 0x0832E881u;
    r2 = 0x0466u;
    r1 = r11;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082b640e:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r8 = 0x00000001u;
    r5 = r5 & 0xFFu;
    r10 = r8;
L082b6418:
    { int64_t _d = (int64_t)(r6) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000008u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b6420;
L082b641c:
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b6460;
L082b6420:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 46));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b64c0;
L082b6428:
    r2 = r3;
    r0 = r3;
    r1 = 0x060C6B7Du;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = 0x0832E881u;
    r2 = 0x0476u;
    r1 = r11;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
    r8 = 0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 46)) = (uint8_t)r8;
    r5 = r3;
    r6 = r3;
    goto L082b6460;
L082b6450:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b639e;
L082b6454:
    r8 = 0x00000000u;
    goto L082b63f2;
L082b645a:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b6418;
L082b6460:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 80));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 47));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 1028));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r1 = 0x060C6BBBu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r8;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b6196;
L082b6488:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 1028));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    { uint64_t _s = (uint64_t)(r2) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r1) - (0x00000064u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000064u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082b64ac;
L082b6494:
    r1 = 0x060C6C3Cu;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r0 = r8;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r1 = 0x0832FD93u;
    r0 = 0x0832E881u;
    r2 = 0x048Du;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082b64ac:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 1028));
    r3 = r3 + r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 1028)) = (uint16_t)r3;
L082b64b8:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082b64c0:
    r0 = 0x0832E881u;
    r2 = 0x047Eu;
    r1 = r11;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082b6460;
    return r0;
}
