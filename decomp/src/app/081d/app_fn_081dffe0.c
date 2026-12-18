/*
 * app_fn_081dffe0 -- S865 stock function at 0x081dffe0.
 *
 * C conversion (Task FA2, 2026-12-18) -- promoted to C-semantic
 * under the no-assembly rule, under the maintainer's 2026-12-18
 * dead-arm gate. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, full chain, fresh Task FA2 run,
 * 2026-12-18): standard seeded differential PASS (128 cases, 128 completed); generic directed corpora 148+96 compared, zero failures; bespoke 21 compared, zero failures (CQ corpus + Task FA hand cases); block coverage 90/91 reachable blocks, the 1 uncovered block proven dead (below).
 * Gate (maintainer decision, 2026-12-18): all REACHABLE blocks covered + zero failures on the full chain + each uncovered block proven unreachable by its recorded entry-state invariant + the C source reproduces those arms as unreachable code (e.g. guarded by a condition the invariant proves false, with the invariant cited in a comment). Behavioural equivalence argument: the arms never execute in the original; the candidate's reachable behaviour is fully differential-proven; the unreachable C exists for source completeness, not as a behavioural claim.
 * Dead arm (invariant recorded by the earlier tranche, adjudication-fa.json): 0x081e043a is entered only from the bne at 0x081e0434 (cmp r4, #1); 0x081e0432 is reached only via the cbnz at 0x081e0416 inside the entry-path loop at 0x081e03cc, whose counter r4 starts at 0, increments by 1 at 0x081e042e, and exits by tail call at r4 == 2 (cmp at 0x081e03dc) -- so r4 is 0 or 1 whenever 0x081e0432 executes, r4 == 1 there (the cbnz), and the bne never fires. Annotated in place.
 * Callees are external symbols (ext_*), resolved by the link map.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d8924(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081df5e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081df6e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083095a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309710(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083098a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_081dffe0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081dffe0;
L081dffe0:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r0;
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r2;
    r4 = r1;
    if (r1 != 0) goto L081dfffa;
L081dffee:
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e03cc;
L081dfff4:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L081dfffa:
    r3 = *(volatile uint32_t *)((_frame + 888));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e03cc;
L081e0002:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081dfff4;
L081e0008:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 440));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 404));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 408));
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 416));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 264));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 264)) + 4);
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 272));
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 336));
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 340));
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 344));
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 276));
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 348));
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 352));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 260));
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 332));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 288));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 280));
    r10 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 280)) + 4);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 356));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r0) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000013u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 360));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r2 = 0x00000020u;
    r0 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000050u;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r8 = 0x00000001u;
    }
    if (fZ) {
        r6 = 0x00001000u;
    }
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 932));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e0264;
L081e0090:
    { int64_t _d = (int64_t)(r5) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00001000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e00a4;
L081e0096:
    { int64_t _d = (int64_t)(r5) - (0x00010000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00010000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e00a4;
L081e009c:
    { int64_t _d = (int64_t)(r5) - (0x00020000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00020000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e0264;
L081e00a4:
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081e00a8:
    r3 = *(volatile uint32_t *)((_frame + 924));
    if (r3 == 0) goto L081e00cc;
L081e00ac:
    { int64_t _d = (int64_t)(r10) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00001000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e00be;
L081e00b2:
    { int64_t _d = (int64_t)(r10) - (0x00010000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00010000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e00be;
L081e00b8:
    { int64_t _d = (int64_t)(r10) - (0x00020000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00020000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e00cc;
L081e00be:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r3 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000070u;
    r3 = r3 + sh_lsl(r5, 2u);
    r2 = *(volatile uint32_t *)((_frame + 924));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -32)) = (uint32_t)r2;
L081e00cc:
    r3 = *(volatile uint32_t *)((_frame + 920));
    if (r3 == 0) goto L081e00f0;
L081e00d0:
    { int64_t _d = (int64_t)(r9) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00001000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e00e2;
L081e00d6:
    { int64_t _d = (int64_t)(r9) - (0x00010000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00010000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e00e2;
L081e00dc:
    { int64_t _d = (int64_t)(r9) - (0x00020000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00020000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e00f0;
L081e00e2:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r3 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000070u;
    r3 = r3 + sh_lsl(r5, 2u);
    r2 = *(volatile uint32_t *)((_frame + 920));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -32)) = (uint32_t)r2;
L081e00f0:
    r3 = *(volatile uint32_t *)((_frame + 916));
    if (r3 == 0) goto L081e0116;
L081e00f4:
    r3 = *(volatile uint32_t *)((_frame + 900));
    { int64_t _d = (int64_t)(r3) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00001000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e0108;
L081e00fc:
    { int64_t _d = (int64_t)(r3) - (0x00010000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00010000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e0108;
L081e0102:
    { int64_t _d = (int64_t)(r3) - (0x00020000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00020000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e0116;
L081e0108:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r3 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000070u;
    r3 = r3 + sh_lsl(r5, 2u);
    r2 = *(volatile uint32_t *)((_frame + 916));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -32)) = (uint32_t)r2;
L081e0116:
    r3 = *(volatile uint32_t *)((_frame + 912));
    if (r3 == 0) goto L081e013c;
L081e011a:
    r3 = *(volatile uint32_t *)((_frame + 896));
    { int64_t _d = (int64_t)(r3) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00001000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e012e;
L081e0122:
    { int64_t _d = (int64_t)(r3) - (0x00010000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00010000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e012e;
L081e0128:
    { int64_t _d = (int64_t)(r3) - (0x00020000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00020000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e013c;
L081e012e:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r3 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000070u;
    r3 = r3 + sh_lsl(r5, 2u);
    r2 = *(volatile uint32_t *)((_frame + 912));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -32)) = (uint32_t)r2;
L081e013c:
    r3 = *(volatile uint32_t *)((_frame + 908));
    if (r3 == 0) goto L081e0162;
L081e0140:
    r3 = *(volatile uint32_t *)((_frame + 892));
    { int64_t _d = (int64_t)(r3) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00001000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e0154;
L081e0148:
    { int64_t _d = (int64_t)(r3) - (0x00010000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00010000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e0154;
L081e014e:
    { int64_t _d = (int64_t)(r3) - (0x00020000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00020000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e0162;
L081e0154:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r3 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000070u;
    r3 = r3 + sh_lsl(r5, 2u);
    r2 = *(volatile uint32_t *)((_frame + 908));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -32)) = (uint32_t)r2;
L081e0162:
    r3 = *(volatile uint32_t *)((_frame + 904));
    if (r3 == 0) goto L081e0186;
L081e0166:
    { int64_t _d = (int64_t)(r11) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00001000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e0178;
L081e016c:
    { int64_t _d = (int64_t)(r11) - (0x00010000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00010000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e0178;
L081e0172:
    { int64_t _d = (int64_t)(r11) - (0x00020000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00020000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e0186;
L081e0178:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r3 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000070u;
    r3 = r3 + sh_lsl(r5, 2u);
    r2 = *(volatile uint32_t *)((_frame + 904));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -32)) = (uint32_t)r2;
L081e0186:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e01aa;
L081e018c:
    { int64_t _d = (int64_t)(r6) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00001000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e019e;
L081e0192:
    { int64_t _d = (int64_t)(r6) - (0x00010000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00010000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e019e;
L081e0198:
    { int64_t _d = (int64_t)(r6) - (0x00020000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00020000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e01aa;
L081e019e:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r3 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000070u;
    r3 = r3 + sh_lsl(r5, 2u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -32)) = (uint32_t)r8;
L081e01aa:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if (fZ) goto L081e026a;
L081e01ae:
    r3 = sh_lsr(r7, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r10 = 0x00000000u;
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r7 & 0x0000001Fu);
    *(volatile uint32_t *)((_frame + 892)) = r10;
    *(volatile uint32_t *)((uint8_t *)((_frame + 892)) + 4) = r10;
    r3 = r2 << (r3 & 0xFFu);
    r11 = 0x1420A864u;
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r3;
L081e01ca:
    { int64_t _d = (int64_t)(r5) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r10)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L081e027a;
L081e01ce:
    r3 = *(volatile uint32_t *)((_frame + 892));
    if (r3 == 0) goto L081e0214;
L081e01d2:
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081df5e0(r0, r1, r2, r3);
    if (r0 != 0) goto L081e020a;
L081e01da:
    r0 = 0x0000000Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081df5e0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L081e020a;
L081e01e4:
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309710(r0, r1, r2, r3);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309710(r0, r1, r2, r3);
    r1 = 0x06012B78u;
    r0 = 0x08339318u;
    r2 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x0000004Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083095a0(r0, r1, r2, r3);
    r0 = 0x0000004Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083095a0(r0, r1, r2, r3);
L081e020a:
    r2 = *(volatile uint32_t *)((_frame + 888));
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_081df6e0(r0, r1, r2, r3);
L081e0214:
    r3 = *(volatile uint32_t *)((_frame + 896));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081dfff4;
L081e021c:
    r0 = 0x00000009u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081df5e0(r0, r1, r2, r3);
    if (r0 != 0) goto L081e0254;
L081e0224:
    r0 = 0x0000000Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081df5e0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L081e0254;
L081e022e:
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309710(r0, r1, r2, r3);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309710(r0, r1, r2, r3);
    r1 = 0x06012BB7u;
    r0 = 0x08339318u;
    r2 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x0000004Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083095a0(r0, r1, r2, r3);
    r0 = 0x0000004Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083095a0(r0, r1, r2, r3);
L081e0254:
    r2 = *(volatile uint32_t *)((_frame + 888));
    r1 = 0x00000009u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_081df6e0(r0, r1, r2, r3);
L081e0264:
    r5 = 0xFFFFFFFFu;
    goto L081e00a8;
L081e026a:
    r1 = 0x06012868u;
    r0 = 0x08339318u;
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r6;
    r3 = r7;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081dfff4;
L081e027a:
    r3 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000050u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r10 << 2)));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000007u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081e0302;
L081e0286:
    switch (r2) {
    case 0: goto L081e0324;
    case 1: goto L081e0292;
    case 2: goto L081e0302;
    case 3: goto L081e0328;
    case 4: goto L081e0302;
    case 5: goto L081e0302;
    case 6: goto L081e0302;
    case 7: goto L081e02fe;
    default: return r0; }
L081e0292:
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081e0294:
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000070u;
    r2 = r3 + sh_lsl(r6, 2u);
    r3 = *(volatile uint32_t *)((_frame + 928));
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -48));
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r8 = r3;
    }
    r0 = r8;
    r0 = ext_081d8924(r0, r1, r2, r3);
    r2 = 0x00000024u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r6 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 908));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + r2));
    r9 = r0;
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e032c;
L081e02c0:
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e0334;
L081e02c4:
    r3 = r6;
    r1 = 0x06012980u;
    r0 = 0x08339318u;
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 876)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 876)) + 4) = r8;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    r1 = 0x060129FFu;
    r2 = 0x0406u;
    r0 = r1 + 0x00000040u;
    r0 = ext_08267e20(r0, r1, r2, r3);
    r3 = 0xBB80u;
    { int64_t _d = (int64_t)(r8) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r3)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081dfff4;
L081e02ee:
    r1 = 0x06012A78u;
    r0 = 0x08339318u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_08309e10(r0, r1, r2, r3);
L081e02fe:
    r6 = 0x00000003u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081e0294;
L081e0302:
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r3;
    r1 = 0x060128D2u;
    r0 = 0x08339318u;
    r3 = r7;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    r1 = 0x0601293Eu;
    r2 = 0x03F7u;
    r0 = r1 + 0x00000040u;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_08267e20(r0, r1, r2, r3);
L081e0324:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081e0294;
L081e0328:
    r6 = 0x00000002u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081e0294;
L081e032c:
    r2 = 0xBB80u;
    { int64_t _d = (int64_t)(r8) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r2)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081e033c;
L081e0334:
    { uint64_t _s = (uint64_t)(r4) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 428)) = (uint8_t)r1;
L081e033c:
    { uint64_t _s = (uint64_t)(r4) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 428));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e03c6;
L081e0346:
    *(volatile uint32_t *)((_frame + 876)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 876)) + 4) = r8;
    r1 = 0x06012ABBu;
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r7;
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 900));
    r1 = *(volatile uint32_t *)((_frame + 904));
    r3 = r6 + sh_lsl(r6, 3u);
    r3 = r3 + r2;
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r11 + sh_lsl(r3, 2u);
    { int64_t _d = (int64_t)(r9) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000001u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r2 = (r2 | r1);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    r3 = 0x00000024u;
    r3 = r3 * r6;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r8 = 0x00000009u;
    }
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + r3));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r8 = 0x00000008u;
    }
    { int64_t _d = (int64_t)(r3) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r9)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e03a0;
L081e0390:
    *(volatile uint32_t *)((_frame + 872)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 872)) + 4) = r3;
    r1 = 0x06012B22u;
    r0 = 0x08339318u;
    r3 = r6;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
L081e03a0:
    r3 = 0x00000024u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r6 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r8) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000009u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + r3)) = (uint8_t)r9;
    r3 = 0x00000001u;
    r6 = r3 << (r6 & 0xFFu);
    r6 = r6 & 0xFFu;
    r3 = *(volatile uint32_t *)((_frame + 896));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = r6;
    }
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 892));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = r6;
    }
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r3;
L081e03c6:
    r10 = r10 + 0x00000001u;
    goto L081e01ca;
L081e03cc:
    r3 = 0x1420AA64u;
    r6 = 0x06012C76u;
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r7 << 2)));
    r5 = 0x08339318u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r6 + 0x0000004Du;
L081e03dc:
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e03ee;
L081e03e0:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L081e03ee:
    r10 = r4 + 0x00000008u;
    r3 = r8 >> (r10 & 0xFFu);
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081e042e;
L081e03fa:
    r0 = r7;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r10;
    r0 = ext_081df6e0(r0, r1, r2, r3);
    r0 = r10;
    r0 = ext_081df5e0(r0, r1, r2, r3);
    if (r0 != 0) goto L081e042e;
L081e040c:
    { uint64_t _s = (uint64_t)(r4) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_081df5e0(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L081e042e;
L081e0416:
    if (r4 != 0) goto L081e0432;
L081e0418:
    r1 = 0x06012BF6u;
    r2 = r4;
L081e041c:
    r0 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x0000004Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083098a0(r0, r1, r2, r3);
    r0 = 0x0000004Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083098a0(r0, r1, r2, r3);
L081e042e:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L081e03dc;
L081e0432:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e043a;
L081e0436:
    r1 = 0x06012C36u;
    goto L081e041c;
/* UNREACHABLE ARM -- block 0x081e043a
 * the bne (cmp r4, #1) arm at 0x081e0434. Invariant
 * (adjudication-fa.json): 0x081e0432 is reached only via the cbnz at 0x081e0416 inside the loop at 0x081e03cc, whose counter r4 starts at 0, increments by 1 at 0x081e042e and exits by tail call at r4 == 2 -- so r4 == 1 whenever 0x081e0432 executes and the bne never fires.
 Reproduced for source completeness under the maintainer's 2026-12-18 dead-arm decision; this arm never executes. */
L081e043a:
    r1 = r6;
    r0 = r5;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    r0 = 0x06012D03u;
    r2 = 0x045Bu;
    r1 = r9;
    r0 = ext_08267e20(r0, r1, r2, r3);
    goto L081e042e;
    return r0;
}
