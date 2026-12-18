/*
 * lc_fn_082f6574 -- S865 stock function at 0x082f6574.
 *
 * C conversion (Task FA2, 2026-12-18) -- promoted to C-semantic
 * under the no-assembly rule, under the maintainer's 2026-12-18
 * dead-arm gate. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, full chain, fresh Task FA2 run,
 * 2026-12-18): standard seeded differential PASS (128 cases, 128 completed); generic directed corpora 148+96 compared, zero failures; bespoke 5 compared, zero failures (Task FA hand cases); block coverage 67/77 reachable blocks, the 10 uncovered blocks proven dead (below).
 * Gate (maintainer decision, 2026-12-18): all REACHABLE blocks covered + zero failures on the full chain + each uncovered block proven unreachable by its recorded entry-state invariant + the C source reproduces those arms as unreachable code (e.g. guarded by a condition the invariant proves false, with the invariant cited in a comment). Behavioural equivalence argument: the arms never execute in the original; the candidate's reachable behaviour is fully differential-proven; the unreachable C exists for source completeness, not as a behavioural claim.
 * Dead arms (Task FA invariants, adjudication-fa.json): the final zero-fill dispatch keys on r7 = 2*[sp+0x24] with [sp+0x24] in {0,1,2} by construction, so r7 in {0,2,4} only; the byte-walk arms need a walked table byte == 1 within index <= 19, and table words 0..19 at 0x08336b74 contain no byte 1; the 0x082f664a sign-fix arm's operand is v-400 in [0,100) in its branch, so the mask's bit 31 can never be set; 0x082f69d0 needs the byte-loop counter == 0 where it is -1 or == 3 mod 4. Each annotated in place.
 * Callees are external symbols (ext_*), resolved by the link map.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082f58d8(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t lc_fn_082f6574(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082f6574;
L082f6574:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r0;
    r11 = r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 92));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f6602;
L082f6584:
    r4 = sh_asr(r3, 0x00000001u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r4) - (0x000000F4u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x000000F4u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = _res;
    if (fN) goto L082f65aa;
L082f658c:
    r2 = 0x55555556u;
    { int64_t _p = (int64_t)(int32_t)r2 * (int64_t)(int32_t)r12; r0 = (uint32_t)_p; r10 = (uint32_t)((uint64_t)_p >> 32); }
    r8 = r10 - sh_asr(r12, 31u);
    r0 = (r8 | 0x00005000u);
    r9 = r8 + sh_lsl(r8, 1u);
    r3 = r12 - r9;
    r5 = (r0 | sh_lsl(r3, 3u));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r5;
    goto L082f66de;
L082f65aa:
    { int64_t _d = (int64_t)(r4) - (0x000000B4u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x000000B4u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = _res;
    if (fN) goto L082f65cc;
L082f65b0:
    r9 = (uint32_t)((int32_t)r8 >> (0x00000004u & 0xFFu));
    r3 = (r9 | 0x00004000u);
    r5 = (r8 & 0x00000003u);
    r7 = (r3 | sh_lsl(r5, 6u));
    r4 = (r8 & 0x0000000Cu);
    r6 = (r7 | sh_lsl(r4, 1u));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r6;
    goto L082f66de;
L082f65cc:
    r2 = 0x38E38E39u;
    { int64_t _p = (int64_t)(int32_t)r2 * (int64_t)(int32_t)r4; r2 = (uint32_t)_p; r6 = (uint32_t)((uint64_t)_p >> 32); }
    r0 = sh_asr(r4, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r9 = sh_asr(r6, 3u) - r0;
    r3 = r9 + sh_lsl(r9, 3u);
    r5 = r4 - sh_lsl(r3, 2u);
    r7 = (r9 | 0x00003000u);
    r4 = 0x2AAAAAABu;
    { int64_t _p = (int64_t)(int32_t)r4 * (int64_t)(int32_t)r5; r4 = (uint32_t)_p; r10 = (uint32_t)((uint64_t)_p >> 32); }
    r12 = r10 - sh_asr(r5, 31u);
    r6 = (r7 | sh_lsl(r12, 3u));
    r8 = r12 + sh_lsl(r12, 1u);
    r2 = r5 - sh_lsl(r8, 1u);
    r0 = (r6 | sh_lsl(r2, 6u));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r0;
    goto L082f66de;
L082f6602:
    { int64_t _d = (int64_t)(r3) - (0x000001F4u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000001F4u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if (fN) goto L082f6624;
L082f6608:
    r4 = 0x55555556u;
    { int64_t _p = (int64_t)(int32_t)r4 * (int64_t)(int32_t)r2; r5 = (uint32_t)_p; r6 = (uint32_t)((uint64_t)_p >> 32); }
    r10 = r6 - sh_asr(r2, 31u);
    r0 = (r10 | 0x0000A000u);
    r3 = r10 + sh_lsl(r10, 1u);
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r7 = (r0 | sh_lsl(r5, 3u));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r7;
    goto L082f66de;
L082f6624:
    { int64_t _d = (int64_t)(r3) - (0x00000190u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000190u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if (fN) goto L082f6670;
L082f662a:
    r3 = 0x66666667u;
    { int64_t _p = (int64_t)(int32_t)r3 * (int64_t)(int32_t)r4; r3 = (uint32_t)_p; r5 = (uint32_t)((uint64_t)_p >> 32); }
    r7 = sh_asr(r4, 0x0000001Fu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r10 = sh_asr(r5, 3u) - r7;
    r2 = r10 + sh_lsl(r10, 2u);
    r4 = r4 - sh_lsl(r2, 2u);
    r6 = (r10 | 0x00001000u);
    r0 = 0x80000003u;
    r8 = (r4 & r0);
    _res = r8;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fN) goto L082f6656;
/* UNREACHABLE ARM -- block 0x082f664a
 * the ands sign-fix arm. Invariant
 * (Task FA, adjudication-fa.json): in this branch the operand is v-400 with v in [400,500) by the two bmi splits, so the operand lies in [0,100) and the masks 0x8000000f/0x80000003 can never set bit 31.
 Reproduced for source completeness under the maintainer's 2026-12-18 dead-arm decision; this arm never executes. */
L082f664a:
    r3 = r8 + 0xFFFFFFFFu;
    r12 = (r3 | ~0x00000003u);
    r8 = r12 + 0x00000001u;
L082f6656:
    r5 = (r6 | sh_lsl(r8, 6u));
    r9 = r4;
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r9 = r4 + 0x00000003u;
    }
    r7 = (uint32_t)((int32_t)r9 >> (0x00000002u & 0xFFu));
    r2 = (r5 | sh_lsl(r7, 3u));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    goto L082f66de;
L082f6670:
    r0 = 0x66666667u;
    { int64_t _p = (int64_t)(int32_t)r0 * (int64_t)(int32_t)r3; r4 = (uint32_t)_p; r5 = (uint32_t)((uint64_t)_p >> 32); }
    r6 = sh_asr(r3, 0x0000001Fu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r7 = sh_asr(r5, 5u) - r6;
    r2 = r7 + sh_lsl(r7, 2u);
    r0 = r3 - sh_lsl(r2, 4u);
    r4 = 0x8000000Fu;
    r6 = (r0 & r4);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fN) goto L082f6696;
L082f668c:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r8 = (r5 | ~0x0000000Fu);
    r6 = r8 + 0x00000001u;
L082f6696:
    r9 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r9 = r0 + 0x0000000Fu;
    }
    r7 = (uint32_t)((int32_t)r9 >> (0x00000004u & 0xFFu));
    r2 = 0x66666667u;
    { int64_t _p = (int64_t)(int32_t)r2 * (int64_t)(int32_t)r3; r5 = (uint32_t)_p; r0 = (uint32_t)((uint64_t)_p >> 32); }
    r10 = (uint32_t)((int32_t)r3 >> (0x0000001Fu & 0xFFu));
    r12 = sh_asr(r0, 5u) - r10;
    r4 = (r12 | sh_lsl(r7, 3u));
    r3 = 0x80000003u;
    r9 = (r6 & r3);
    _res = r9;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fN) goto L082f66ca;
L082f66be:
    r5 = r9 + 0xFFFFFFFFu;
    r8 = (r5 | ~0x00000003u);
    r9 = r8 + 0x00000001u;
L082f66ca:
    r7 = (r4 | sh_lsl(r9, 9u));
    r2 = r6;
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r2 = r6 + 0x00000003u;
    }
    r6 = sh_asr(r2, 0x00000002u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = (r7 | sh_lsl(r6, 6u));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r0;
L082f66de:
    r7 = *(volatile uint32_t *)((_frame + 952));
    r4 = (r7 >> 15) & 0x00000001u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 44)) = (uint32_t)r4;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 28));
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f66fa;
L082f66ec:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 64));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000002u;
    }
    if (fZ) {
        r0 = 0x00000001u;
    }
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    goto L082f66fe;
L082f66fa:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r1;
L082f66fe:
    r3 = *(volatile uint32_t *)((_frame + 980));
    r5 = r3 + sh_lsl(r3, 1u);
    r7 = *(volatile uint32_t *)((_frame + 952));
    r12 = (r7 >> 12) & 0x00000007u;
    r4 = r12 + sh_lsl(r5, 1u);
    r6 = 0x08336B74u;
    r10 = r6 + sh_lsl(r4, 2u);
    r1 = r10 + 0x00000001u;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r1;
    r2 = r10 + 0x00000005u;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r2;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r0;
    r9 = r0;
L082f6726:
    r3 = *(volatile uint32_t *)((_frame + 952));
    r4 = (r3 & 0x00000007u);
    r5 = sh_lsr(r3, 0x00000003u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r5;
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f67ee;
L082f6734:
    r6 = *(volatile uint32_t *)((_frame + 948));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r6;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + -1));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = _res;
    if (fN) goto L082f67de;
L082f6744:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = r3 << (r4 & 0xFFu);
    r8 = lr_ + 0xFFFFFFFFu;
    r5 = *(volatile uint32_t *)((_frame + 1024));
    r1 = (r10 & 0x00000003u);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r1;
    r6 = *(volatile uint32_t *)((_frame + 956));
    r0 = r11;
    r1 = r4;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r0;
    r6 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r8;
    r5 += 4;
    r7 = r10 + 0xFFFFFFFFu;
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f6982;
/* UNREACHABLE ARM -- block 0x082f6774
 * byte-walk arm. Invariant
 * (Task FA, adjudication-fa.json): the walk index is ubfx(enc,12,3) + 6*[sp+0x24] <= 19 and table words 0..19 at 0x08336b74 contain no byte 1 (first is word 28), so the walked byte can never be 1.
 Reproduced for source completeness under the maintainer's 2026-12-18 dead-arm decision; this arm never executes. */
L082f6774:
    goto L082f67ce;
L082f6776:
    r12 = r7;
    r7 = r8;
    r8 = r12;
    goto L082f6782;
L082f677e:
    r7 = r8;
    r8 = r2;
L082f6782:
    r0 = r11;
    r1 = r4;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r0;
    r6 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r7;
    r5 += 4;
    r10 = r6 + 0x00000004u;
    r0 = r11;
    r1 = r4;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + -4)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r7;
    r0 = r11;
    r1 = r4;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r7;
    { uint64_t _s = (uint64_t)(r6) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r0 = r11;
    r1 = r4;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + -4)) = (uint32_t)r0;
    { uint64_t _s = (uint64_t)(r5) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + -4)) = (uint32_t)r7;
    r8 = r8 - 0x00000004u;
    { int64_t _d = (int64_t)(r8) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0xFFFFFFFFu)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f6782;
L082f67ce:
    r3 = *(volatile uint32_t *)((_frame + 960));
    r1 = sh_lsl(r3, 0x00000002u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = *(volatile uint32_t *)((_frame + 956));
    r5 = r5 + r1;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r5;
    r6 = *(volatile uint32_t *)((_frame + 1024));
    r6 = r6 + r1;
    *(volatile uint32_t *)((_frame + 1024)) = (uint32_t)r6;
L082f67de:
    r0 = *(volatile uint32_t *)((_frame + 976));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -1));
    r7 = *(volatile uint32_t *)((_frame + 964));
    r4 = r4 * r2 + r7;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r4;
    goto L082f6878;
L082f67ee:
    r7 = *(volatile uint32_t *)((_frame + 948));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + -1));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    if (fN) goto L082f6878;
L082f67f8:
    r4 = (r6 & 0x00000007u);
    r2 = *(volatile uint32_t *)((_frame + 956));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r9;
    r2 += 4;
    r3 = *(volatile uint32_t *)((_frame + 1024));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r9;
    r3 += 4;
    r8 = r6 + 0xFFFFFFFFu;
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f69d2;
/* UNREACHABLE ARM -- block 0x082f6812
 * byte-walk arm. Invariant
 * (Task FA, adjudication-fa.json): the walk index is ubfx(enc,12,3) + 6*[sp+0x24] <= 19 and table words 0..19 at 0x08336b74 contain no byte 1 (first is word 28), so the walked byte can never be 1.
 Reproduced for source completeness under the maintainer's 2026-12-18 dead-arm decision; this arm never executes. */
L082f6812:
    goto L082f686a;
L082f6814:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r9;
    r2 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r9;
    r3 += 4;
    r12 = r2 + 0x00000004u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + -4)) = (uint32_t)r9;
    r10 = r3 + 0x00000004u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + -4)) = (uint32_t)r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint32_t)r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint32_t)r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint32_t)r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 12)) = (uint32_t)r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint32_t)r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 16)) = (uint32_t)r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint32_t)r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20)) = (uint32_t)r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint32_t)r9;
    { uint64_t _s = (uint64_t)(r2) + (0x0000001Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x0000001Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -4)) = (uint32_t)r9;
    { uint64_t _s = (uint64_t)(r3) + (0x0000001Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x0000001Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -4)) = (uint32_t)r9;
    r8 = r8 - 0x00000008u;
    { int64_t _d = (int64_t)(r8) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0xFFFFFFFFu)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f6814;
L082f686a:
    r0 = sh_lsl(r1, 0x00000002u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = *(volatile uint32_t *)((_frame + 956));
    r5 = r5 + r0;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r5;
    r7 = *(volatile uint32_t *)((_frame + 1024));
    r7 = r7 + r0;
    *(volatile uint32_t *)((_frame + 1024)) = (uint32_t)r7;
L082f6878:
    r3 = *(volatile uint32_t *)((_frame + 948));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r1;
    r5 = *(volatile uint32_t *)((_frame + 972));
    { int64_t _d = (int64_t)(r1) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r5)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f6726;
L082f6886:
    r6 = *(volatile uint32_t *)((_frame + 980));
    r7 = sh_lsl(r6, 0x00000001u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)((_frame + 956));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r3;
    r1 += 4;
    r2 = *(volatile uint32_t *)((_frame + 1024));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r2 += 4;
    r9 = r7 + 0xFFFFFFFFu;
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f690a;
L082f68a0:
    goto L082f6902;
/* UNREACHABLE ARM -- block 0x082f68c0
 * the bulk loop. Invariant
 * (Task FA, adjudication-fa.json): entry needs sb == -1 mod 8 after the dispatch cascade, i.e. r7 >= 15, but the dispatch keys on r7 = 2*[sp+0x24] with [sp+0x24] in {0,1,2}, so r7 in {0,2,4} only.
 Reproduced for source completeness under the maintainer's 2026-12-18 dead-arm decision; this arm never executes. */
L082f68c0:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r3;
    r1 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r2 += 4;
    r11 = r1 + 0x00000004u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + -4)) = (uint32_t)r3;
    r12 = r2 + 0x00000004u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + -4)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 8)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 12)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 12)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 16)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 16)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 20)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r1) + (0x0000001Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000001Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -4)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r2) + (0x0000001Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x0000001Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -4)) = (uint32_t)r3;
    r9 = r9 - 0x00000008u;
    { int64_t _d = (int64_t)(r9) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0xFFFFFFFFu)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f68c0;
L082f6902:
    r0 = *(volatile uint32_t *)((_frame + 964));
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082f690a:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f68c0;
L082f690e:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f696e;
L082f6912:
    { int64_t _d = (int64_t)(r7) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000002u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f6962;
L082f6916:
    { int64_t _d = (int64_t)(r7) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000003u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f6956;
L082f691a:
    { int64_t _d = (int64_t)(r7) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000004u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f694a;
/* UNREACHABLE ARM -- block 0x082f691e
 * the r7 == 5 compare arm of the final zero-fill dispatch. Invariant
 * (Task FA, adjudication-fa.json): the dispatch keys on r7 = 2*[sp+0x24] with [sp+0x24] in {0,1,2} by construction at 0x082f66ec/66fa, so r7 in {0,2,4} only and 5 can never be selected.
 Reproduced for source completeness under the maintainer's 2026-12-18 dead-arm decision; this arm never executes. */
L082f691e:
    { int64_t _d = (int64_t)(r7) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000005u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f693e;
/* UNREACHABLE ARM -- block 0x082f6922
 * the r7 == 6 compare arm of the final zero-fill dispatch. Invariant
 * (Task FA, adjudication-fa.json): the dispatch keys on r7 = 2*[sp+0x24] with [sp+0x24] in {0,1,2}, so r7 in {0,2,4} only and 6 can never be selected.
 Reproduced for source completeness under the maintainer's 2026-12-18 dead-arm decision; this arm never executes. */
L082f6922:
    { int64_t _d = (int64_t)(r7) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000006u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f6932;
/* UNREACHABLE ARM -- block 0x082f6926
 * the r7 >= 7 fallthrough body of the final zero-fill dispatch. Invariant
 * (Task FA, adjudication-fa.json): the dispatch keys on r7 = 2*[sp+0x24] with [sp+0x24] in {0,1,2}, so r7 in {0,2,4} only and >= 7 can never be selected.
 Reproduced for source completeness under the maintainer's 2026-12-18 dead-arm decision; this arm never executes. */
L082f6926:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r3;
    r1 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r2 += 4;
    r9 = r9 + 0xFFFFFFFFu;
/* UNREACHABLE ARM -- block 0x082f6932
 * the r7 == 6 arm body of the final zero-fill dispatch. Invariant
 * (Task FA, adjudication-fa.json): the dispatch keys on r7 = 2*[sp+0x24] with [sp+0x24] in {0,1,2}, so r7 in {0,2,4} only and 6 can never be selected.
 Reproduced for source completeness under the maintainer's 2026-12-18 dead-arm decision; this arm never executes. */
L082f6932:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r3;
    r1 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r2 += 4;
    r9 = r9 + 0xFFFFFFFFu;
/* UNREACHABLE ARM -- block 0x082f693e
 * the r7 == 5 arm body of the final zero-fill dispatch. Invariant
 * (Task FA, adjudication-fa.json): the dispatch keys on r7 = 2*[sp+0x24] with [sp+0x24] in {0,1,2}, so r7 in {0,2,4} only and 5 can never be selected.
 Reproduced for source completeness under the maintainer's 2026-12-18 dead-arm decision; this arm never executes. */
L082f693e:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r3;
    r1 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r2 += 4;
    r9 = r9 + 0xFFFFFFFFu;
L082f694a:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r3;
    r1 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r2 += 4;
    r9 = r9 + 0xFFFFFFFFu;
L082f6956:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r3;
    r1 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r2 += 4;
    r9 = r9 + 0xFFFFFFFFu;
L082f6962:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r3;
    r1 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r2 += 4;
    r9 = r9 + 0xFFFFFFFFu;
L082f696e:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r3;
    r1 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r2 += 4;
    r9 = r9 + 0xFFFFFFFFu;
    { int64_t _d = (int64_t)(r9) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0xFFFFFFFFu)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f68c0;
L082f6980:
    goto L082f6902;
L082f6982:
    r0 = *(volatile uint32_t *)((_frame + 968));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f6776;
L082f698a:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f69b6;
L082f698e:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f69a4;
L082f6992:
    r0 = r11;
    r1 = r4;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r0;
    r6 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r8;
    r5 += 4;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L082f69a4:
    r0 = r11;
    r1 = r4;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r0;
    r6 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r8;
    r5 += 4;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L082f69b6:
    r0 = r11;
    r1 = r4;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r0;
    r6 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r8;
    r5 += 4;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0xFFFFFFFFu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f677e;
/* UNREACHABLE ARM -- block 0x082f69d0
 * the byte-loop exit arm. Invariant
 * (Task FA, adjudication-fa.json): it needs the byte-loop counter r7 == 0 at 0x082f69c6, but r7 there is b-2-((b-1)&3) for walked byte b, which is -1 or == 3 mod 4, never 0.
 Reproduced for source completeness under the maintainer's 2026-12-18 dead-arm decision; this arm never executes. */
L082f69d0:
    goto L082f67ce;
L082f69d2:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f6814;
L082f69d8:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f6a38;
L082f69dc:
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f6a2c;
L082f69e0:
    { int64_t _d = (int64_t)(r4) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000003u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f6a20;
L082f69e4:
    { int64_t _d = (int64_t)(r4) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000004u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f6a14;
L082f69e8:
    { int64_t _d = (int64_t)(r4) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000005u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f6a08;
L082f69ec:
    { int64_t _d = (int64_t)(r4) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000006u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f69fc;
L082f69f0:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r9;
    r2 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r9;
    r3 += 4;
    r8 = r8 + 0xFFFFFFFFu;
L082f69fc:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r9;
    r2 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r9;
    r3 += 4;
    r8 = r8 + 0xFFFFFFFFu;
L082f6a08:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r9;
    r2 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r9;
    r3 += 4;
    r8 = r8 + 0xFFFFFFFFu;
L082f6a14:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r9;
    r2 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r9;
    r3 += 4;
    r8 = r8 + 0xFFFFFFFFu;
L082f6a20:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r9;
    r2 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r9;
    r3 += 4;
    r8 = r8 + 0xFFFFFFFFu;
L082f6a2c:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r9;
    r2 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r9;
    r3 += 4;
    r8 = r8 + 0xFFFFFFFFu;
L082f6a38:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r9;
    r2 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r9;
    r3 += 4;
    r8 = r8 + 0xFFFFFFFFu;
    { int64_t _d = (int64_t)(r8) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0xFFFFFFFFu)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f6814;
L082f6a4c:
    goto L082f686a;
    return r0;
}
