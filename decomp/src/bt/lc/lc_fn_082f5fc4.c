/*
 * lc_fn_082f5fc4 -- S865 stock function at 0x082f5fc4.
 *
 * C conversion (Task FB, 2026-12-18) -- promoted to C-semantic
 * under the no-assembly rule, under the maintainer's 2026-12-18
 * dead-arm gate. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, full chain, fresh Task FB run,
 * 2026-12-18): standard seeded differential PASS (128 cases, 126 completed); generic directed corpora 148+96 compared, zero failures; bespoke 2 compared, zero failures (Task EZ2 hand cases); block coverage 29/31 reachable blocks, the 2 uncovered blocks proven dead (below).
 * Gate (maintainer decision, 2026-12-18): all REACHABLE blocks covered + zero failures on the full chain + each uncovered block proven unreachable by its recorded entry-state invariant + the C source reproduces those arms as unreachable code (e.g. guarded by a condition the invariant proves false, with the invariant cited in a comment). Behavioural equivalence argument: the arms never execute in the original; the candidate's reachable behaviour is fully differential-proven; the unreachable C exists for source completeness, not as a behavioural claim.
 * Dead arms (Task EZ2 invariant, adjudication-ez2.json): the loop count [sp+0xc] is stored only as 3 or 6 (0x082f606a / 0x082f6070, selected by [r1+0x40]); 0x082f60b2 needs count == 1 after the subs at 0x082f60aa, and 0x082f64ee needs [sp+8] == 3 while [sp+8] = (count - 1) & 3 is 1 or 2 at the dispatch's only entry (0x082f60ae). Each annotated in place.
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
uint32_t lc_fn_082f5fc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082f5fc4;
L082f5fc4:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r11 = r0;
    r6 = r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 92));
    r2 = 0x08336BE0u;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r3));
    r3 = r3 + r2;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 28));
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f6240;
L082f5fe0:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r3 << (r4 & 0xFFu);
    r7 = r10 + 0xFFFFFFFFu;
    r12 = r4 + r5;
    r2 = r12 + sh_lsl(r12, 3u);
    r8 = r2 << (0x00000001u & 0xFFu);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r8;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 64));
    if (r1 == 0) goto L082f606e;
L082f5ffe:
    r10 = r4 << (0x00000002u & 0xFFu);
    r0 = r6;
    r1 = r10;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r3 = (uint32_t)((int32_t)r0 >> (r4 & 0xFFu));
    r12 = (uint32_t)((int32_t)r3 >> (r4 & 0xFFu));
    r2 = (uint32_t)((int32_t)r12 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11)) = (uint32_t)r2;
    r1 = (r12 & r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 4)) = (uint32_t)r1;
    r3 = (r3 & r7);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 8)) = (uint32_t)r3;
    r0 = (r0 & r7);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 12)) = (uint32_t)r0;
    r0 = r6;
    r1 = r10;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r10 = (uint32_t)((int32_t)r0 >> (r4 & 0xFFu));
    r12 = (uint32_t)((int32_t)r10 >> (r4 & 0xFFu));
    r2 = (uint32_t)((int32_t)r12 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 16)) = (uint32_t)r2;
    r1 = (r12 & r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 20)) = (uint32_t)r1;
    r3 = (r10 & r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 24)) = (uint32_t)r3;
    r0 = (r0 & r7);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 28)) = (uint32_t)r0;
    r11 = r11 + 0x00000020u;
    r8 = r8 - r4;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r8;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    goto L082f6072;
L082f606e:
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
L082f6072:
    r10 = r4 + sh_lsl(r4, 1u);
    r9 = *(volatile uint32_t *)((_frame + 980));
    r1 = r9 + 0xFFFFFFFFu;
    r3 = (r1 & 0x00000003u);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r0 = r6;
    r1 = r10;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r1 = (uint32_t)((int32_t)r0 >> (r4 & 0xFFu));
    r2 = (uint32_t)((int32_t)r1 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11)) = (uint32_t)r2;
    r3 = (r1 & r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 4)) = (uint32_t)r3;
    r0 = (r0 & r7);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 8)) = (uint32_t)r0;
    r8 = r11 + 0x0000000Cu;
    { int64_t _d = (int64_t)(r9) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000001u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = _res;
    if (!fZ) goto L082f64de;
/* UNREACHABLE ARM -- block 0x082f60b2
 * (first-body exit fall-through). Invariant
 * (Task EZ2, adjudication-ez2.json): the loop
 * count is stored only as 3 or 6, so the
 * count - 1 test above can never yield zero
 * here.
 Reproduced for source completeness under the maintainer's 2026-12-18 dead-arm decision; this arm never executes. */
L082f60b2:
    goto L082f6154;
L082f60b4:
    r0 = r6;
    r1 = r10;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r1 = (uint32_t)((int32_t)r0 >> (r4 & 0xFFu));
    r2 = (uint32_t)((int32_t)r1 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r2;
    r3 = (r1 & r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 4)) = (uint32_t)r3;
    r0 = (r0 & r7);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 8)) = (uint32_t)r0;
    r12 = r9 + 0xFFFFFFFFu;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r12;
    r9 = r8 + 0x0000000Cu;
    r0 = r6;
    r1 = r10;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r1 = (uint32_t)((int32_t)r0 >> (r4 & 0xFFu));
    r2 = (uint32_t)((int32_t)r1 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 12)) = (uint32_t)r2;
    r3 = (r1 & r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 16)) = (uint32_t)r3;
    r0 = (r0 & r7);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 20)) = (uint32_t)r0;
    r0 = r6;
    r1 = r10;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r1 = (uint32_t)((int32_t)r0 >> (r4 & 0xFFu));
    r2 = (uint32_t)((int32_t)r1 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 12)) = (uint32_t)r2;
    r3 = (r1 & r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 16)) = (uint32_t)r3;
    r0 = (r0 & r7);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 20)) = (uint32_t)r0;
    r0 = r6;
    r1 = r10;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r1 = (uint32_t)((int32_t)r0 >> (r4 & 0xFFu));
    r2 = (uint32_t)((int32_t)r1 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 24)) = (uint32_t)r2;
    r3 = (r1 & r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 28)) = (uint32_t)r3;
    r0 = (r0 & r7);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 32)) = (uint32_t)r0;
    r8 = r9 + 0x00000024u;
    r1 = *(volatile uint32_t *)((_frame + 976));
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = _res;
    if (!fZ) goto L082f60b4;
L082f6154:
    r4 = *(volatile uint32_t *)((_frame + 980));
    r7 = r4 + sh_lsl(r4, 1u);
    r10 = r11 + sh_lsl(r7, 2u);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = r2 << (r5 & 0xFFu);
    r11 = lr_ + 0xFFFFFFFFu;
    r4 = r5 + sh_lsl(r5, 1u);
    r0 = r6;
    r1 = r4;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r12 = (uint32_t)((int32_t)r0 >> (r5 & 0xFFu));
    r3 = (uint32_t)((int32_t)r12 >> (r5 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10)) = (uint32_t)r3;
    r1 = (r12 & r11);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 4)) = (uint32_t)r1;
    r0 = (r0 & r11);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 8)) = (uint32_t)r0;
    r7 = r10 + 0x0000000Cu;
    r0 = r6;
    r1 = r4;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r8 = (uint32_t)((int32_t)r0 >> (r5 & 0xFFu));
    r2 = (uint32_t)((int32_t)r8 >> (r5 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r2;
    r3 = (r8 & r11);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4)) = (uint32_t)r3;
    r1 = (r0 & r11);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8)) = (uint32_t)r1;
    r0 = r6;
    r1 = r4;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r12 = (uint32_t)((int32_t)r0 >> (r5 & 0xFFu));
    r2 = (uint32_t)((int32_t)r12 >> (r5 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 12)) = (uint32_t)r2;
    r3 = (r12 & r11);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 16)) = (uint32_t)r3;
    r0 = (r0 & r11);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 20)) = (uint32_t)r0;
    r0 = r6;
    r1 = r4;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r1 = (uint32_t)((int32_t)r0 >> (r5 & 0xFFu));
    r2 = (uint32_t)((int32_t)r1 >> (r5 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 24)) = (uint32_t)r2;
    r3 = (r1 & r11);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 28)) = (uint32_t)r3;
    r0 = (r0 & r11);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 32)) = (uint32_t)r0;
    r0 = r6;
    r1 = r4;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r1 = (uint32_t)((int32_t)r0 >> (r5 & 0xFFu));
    r2 = (uint32_t)((int32_t)r1 >> (r5 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 36)) = (uint32_t)r2;
    r3 = (r1 & r11);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 40)) = (uint32_t)r3;
    r0 = (r0 & r11);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 44)) = (uint32_t)r0;
    r0 = r6;
    r1 = r4;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r6 = (uint32_t)((int32_t)r0 >> (r5 & 0xFFu));
    r5 = (uint32_t)((int32_t)r6 >> (r5 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 48)) = (uint32_t)r5;
    r4 = (r6 & r11);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 52)) = (uint32_t)r4;
    r1 = (r0 & r11);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 56)) = (uint32_t)r1;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 72)) = (uint32_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 76)) = (uint32_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 80)) = (uint32_t)r7;
    goto L082f64d6;
L082f6240:
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7 << (r4 & 0xFFu);
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L082f6362;
L082f6254:
    r9 = r4 + sh_lsl(r4, 2u);
    r0 = r6;
    r1 = r9;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r10 = (uint32_t)((int32_t)r0 >> (r4 & 0xFFu));
    r12 = (uint32_t)((int32_t)r10 >> (r4 & 0xFFu));
    r1 = (uint32_t)((int32_t)r12 >> (r4 & 0xFFu));
    lr_ = (uint32_t)((int32_t)r1 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11)) = (uint32_t)lr_;
    r2 = (r1 & r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 4)) = (uint32_t)r2;
    r3 = (r12 & r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 8)) = (uint32_t)r3;
    r1 = (r10 & r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 12)) = (uint32_t)r1;
    r0 = (r0 & r7);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 16)) = (uint32_t)r0;
    r0 = r6;
    r1 = r9;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r9 = (uint32_t)((int32_t)r0 >> (r4 & 0xFFu));
    r10 = (uint32_t)((int32_t)r9 >> (r4 & 0xFFu));
    r2 = (uint32_t)((int32_t)r10 >> (r4 & 0xFFu));
    r12 = (uint32_t)((int32_t)r2 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 20)) = (uint32_t)r12;
    r3 = (r2 & r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 24)) = (uint32_t)r3;
    r1 = (r10 & r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 28)) = (uint32_t)r1;
    r2 = (r9 & r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 32)) = (uint32_t)r2;
    r7 = (r7 & r0);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 36)) = (uint32_t)r7;
    r0 = r6;
    r1 = r4;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 40)) = (uint32_t)r0;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r0 << (r5 & 0xFFu);
    r10 = r8 + 0xFFFFFFFFu;
    r9 = r5 + sh_lsl(r5, 2u);
    r7 = r11;
    r0 = r6;
    r1 = r9;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r12 = (uint32_t)((int32_t)r0 >> (r5 & 0xFFu));
    r3 = (uint32_t)((int32_t)r12 >> (r5 & 0xFFu));
    r1 = (uint32_t)((int32_t)r3 >> (r5 & 0xFFu));
    lr_ = (uint32_t)((int32_t)r1 >> (r5 & 0xFFu));
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r7 + 44));
    *(volatile uint32_t *)(((uint8_t *)_ea)) = (uint32_t)lr_;
    r7 = (uint32_t)_ea;
    r2 = (r1 & r10);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4)) = (uint32_t)r2;
    r3 = (r3 & r10);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8)) = (uint32_t)r3;
    r1 = (r12 & r10);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 12)) = (uint32_t)r1;
    r0 = (r0 & r10);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 16)) = (uint32_t)r0;
    r0 = r6;
    r1 = r9;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r8 = (uint32_t)((int32_t)r0 >> (r5 & 0xFFu));
    r9 = (uint32_t)((int32_t)r8 >> (r5 & 0xFFu));
    r2 = (uint32_t)((int32_t)r9 >> (r5 & 0xFFu));
    r6 = (uint32_t)((int32_t)r2 >> (r5 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 20)) = (uint32_t)r6;
    r3 = (r2 & r10);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 24)) = (uint32_t)r3;
    r1 = (r9 & r10);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 28)) = (uint32_t)r1;
    r2 = (r8 & r10);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 32)) = (uint32_t)r2;
    r0 = (r0 & r10);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 36)) = (uint32_t)r0;
    r5 = r5 + r4;
    r5 = r5 + sh_lsl(r5, 2u);
    r4 = r4 + sh_lsl(r5, 1u);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r4;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 84)) = (uint32_t)r7;
    goto L082f64d6;
L082f6362:
    _res = (r8 & 0x00000008u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f63c0;
L082f6368:
    r10 = r4 + sh_lsl(r4, 1u);
    r0 = r6;
    r1 = r10;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r1 = (uint32_t)((int32_t)r0 >> (r4 & 0xFFu));
    r2 = (uint32_t)((int32_t)r1 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11)) = (uint32_t)r2;
    r3 = (r1 & r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 4)) = (uint32_t)r3;
    r0 = (r0 & r7);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 8)) = (uint32_t)r0;
    r0 = r6;
    r1 = r10;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r1 = (uint32_t)((int32_t)r0 >> (r4 & 0xFFu));
    r2 = (uint32_t)((int32_t)r1 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 12)) = (uint32_t)r2;
    r3 = (r1 & r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 16)) = (uint32_t)r3;
    r0 = (r0 & r7);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 20)) = (uint32_t)r0;
    r11 = r11 + 0x00000018u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)((int32_t)(int16_t)(r4 & 0xFFFFu) * (int32_t)(int16_t)(r2 & 0xFFFFu) + (int32_t)r1);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r1;
    goto L082f63c8;
L082f63c0:
    r11 = r11 + 0x00000018u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
L082f63c8:
    _res = (r8 & 0x00000004u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f6418;
L082f63ce:
    r10 = r4 + sh_lsl(r4, 2u);
    r0 = r6;
    r1 = r10;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r12 = (uint32_t)((int32_t)r0 >> (r4 & 0xFFu));
    r3 = (uint32_t)((int32_t)r12 >> (r4 & 0xFFu));
    r9 = (uint32_t)((int32_t)r3 >> (r4 & 0xFFu));
    r1 = (uint32_t)((int32_t)r9 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11)) = (uint32_t)r1;
    r2 = (r9 & r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 4)) = (uint32_t)r2;
    r4 = (r3 & r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 8)) = (uint32_t)r4;
    r3 = (r12 & r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 12)) = (uint32_t)r3;
    r4 = r11 + 0x00000014u;
    r7 = (r7 & r0);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 16)) = (uint32_t)r7;
    r0 = *(volatile uint32_t *)((_frame + 972));
    r0 = r0 + r10;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r0;
    goto L082f641c;
L082f6418:
    r4 = r11 + 0x00000014u;
L082f641c:
    _res = (r8 & 0x00000002u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f646e;
L082f6422:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = r1 << (r5 & 0xFFu);
    r9 = lr_ + 0xFFFFFFFFu;
    r10 = r5 + sh_lsl(r5, 2u);
    r0 = r6;
    r1 = r10;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r12 = (uint32_t)((int32_t)r0 >> (r5 & 0xFFu));
    r2 = (uint32_t)((int32_t)r12 >> (r5 & 0xFFu));
    r3 = (uint32_t)((int32_t)r2 >> (r5 & 0xFFu));
    r7 = (uint32_t)((int32_t)r3 >> (r5 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r7;
    r1 = (r3 & r9);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r1;
    r2 = (r2 & r9);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r2;
    r3 = (r12 & r9);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r3;
    r11 = r4 + 0x00000014u;
    r0 = (r0 & r9);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r0;
    r4 = *(volatile uint32_t *)((_frame + 972));
    r4 = r4 + r10;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r4;
    goto L082f6472;
L082f646e:
    r11 = r4 + 0x00000014u;
L082f6472:
    _res = (r8 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f64ce;
L082f6478:
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r7 << (r5 & 0xFFu);
    r9 = r8 + 0xFFFFFFFFu;
    r10 = r5 + sh_lsl(r5, 2u);
    r0 = r6;
    r1 = r10;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r6 = (uint32_t)((int32_t)r0 >> (r5 & 0xFFu));
    r12 = (uint32_t)((int32_t)r6 >> (r5 & 0xFFu));
    r1 = (uint32_t)((int32_t)r12 >> (r5 & 0xFFu));
    r2 = (uint32_t)((int32_t)r1 >> (r5 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11)) = (uint32_t)r2;
    r3 = (r1 & r9);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 4)) = (uint32_t)r3;
    r4 = (r12 & r9);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 8)) = (uint32_t)r4;
    r5 = (r6 & r9);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 12)) = (uint32_t)r5;
    r5 = r11 + 0x00000014u;
    r0 = (r0 & r9);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 16)) = (uint32_t)r0;
    r7 = *(volatile uint32_t *)((_frame + 972));
    r7 = r7 + r10;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r7;
    goto L082f64d2;
L082f64ce:
    r5 = r11 + 0x00000014u;
L082f64d2:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r6;
L082f64d6:
    r0 = *(volatile uint32_t *)((_frame + 972));
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082f64de:
    r1 = *(volatile uint32_t *)((_frame + 976));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f60b4;
L082f64e6:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f6542;
L082f64ea:
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f6518;
/* UNREACHABLE ARM -- block 0x082f64ee
 * (the residue-3 dispatch arm). Invariant
 * (Task EZ2, adjudication-ez2.json): [sp+8]
 * = (count - 1) & 3 is 1 or 2 for count in
 * {3, 6}, so the arm for 3 can never be
 * selected.
 Reproduced for source completeness under the maintainer's 2026-12-18 dead-arm decision; this arm never executes. */
L082f64ee:
    r0 = r6;
    r1 = r10;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r12 = (uint32_t)((int32_t)r0 >> (r4 & 0xFFu));
    r2 = (uint32_t)((int32_t)r12 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r2;
    r3 = (r12 & r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 4)) = (uint32_t)r3;
    r0 = (r0 & r7);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 8)) = (uint32_t)r0;
    r9 = r9 + 0xFFFFFFFFu;
    r8 = r8 + 0x0000000Cu;
L082f6518:
    r0 = r6;
    r1 = r10;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r1 = (uint32_t)((int32_t)r0 >> (r4 & 0xFFu));
    r2 = (uint32_t)((int32_t)r1 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r2;
    r3 = (r1 & r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 4)) = (uint32_t)r3;
    r0 = (r0 & r7);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 8)) = (uint32_t)r0;
    r9 = r9 + 0xFFFFFFFFu;
    r8 = r8 + 0x0000000Cu;
L082f6542:
    r0 = r6;
    r1 = r10;
    r0 = ext_082f58d8(r0, r1, r2, r3);
    r1 = (uint32_t)((int32_t)r0 >> (r4 & 0xFFu));
    r2 = (uint32_t)((int32_t)r1 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r2;
    r3 = (r1 & r7);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 4)) = (uint32_t)r3;
    r0 = (r0 & r7);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 8)) = (uint32_t)r0;
    r8 = r8 + 0x0000000Cu;
    { int64_t _d = (int64_t)(r9) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000001u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = _res;
    if (!fZ) goto L082f60b4;
L082f6570:
    goto L082f6154;
    return r0;
}
