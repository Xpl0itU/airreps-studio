/*
 * gap_conn_event_proc__0827928c -- S865 stock function at 0x0827928c (ledger extent 448 bytes).
 *
 * C conversion (Task DP, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dp.py, 2026-12-15): standard 128-case seeded differential PASS (Task DO); generic directed corpus re-run at a 300,000-instruction cap: 148 compared cases, zero failures; bespoke valid-object corpus (4 cases: type-0x20 record loop incl. the no-table-match tail, type-0x40 one- and two-node walks) zero failures; block coverage 25/25. DO's reported candidate non-return was a harness artefact, root-caused in DP: the directed runner's 40,000-instruction cap sits just above the originals' cyclic-walk completion counts (36,520 and 39,159 instructions) while the sim-backend candidates need ~1.6x the instructions per walk iteration (57,976 and 59,658). At a 300,000 cap both candidates complete every case with identical results; no translation divergence exists. 
 * Callees are external symbols (ext_*), resolved by the link map.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd6ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bbec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827161c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082828f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);

static int _shc;
static inline uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t gap_conn_event_proc__0827928c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int _itfN = 0, _itfZ = 0, _itfC = 0, _itfV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0827928c;
L0827928c:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 2));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 3));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r5 = r0;
    r3 = r0;
    r1 = 0x060464A2u;
    r0 = 0x0830F803u;
    r4 = r2;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000020u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827940a;
L082792c0:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08279448;
L082792c6:
    r6 = 0x142086D0u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r4 += 1;
    r8 = 0x0832C789u;
    r9 = 0x06046334u;
    r10 = 0x0830F803u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1)) = (uint8_t)r3;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082792dc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08279316;
L082792e2:
    *(volatile uint8_t *)((_frame + 980)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r0 = 0x10000039u;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r0 = ext_08272104(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    if (r1 == 0) goto L0827930e;
L082792fc:
    r3 = 0x0125u;
    r2 = 0x0832C789u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = r3;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4)) + 4) = r3;
L0827930e:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
L08279310:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L08279316:
    r2 = 0x00000114u;
    r1 = r8;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082828f4(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08279448;
L0827932a:
    r2 = 0x0000007Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828380c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 15));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = r10;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08279356:
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L082793f2;
L0827935a:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    if (r0 != 0) goto L0827936a;
L0827935e:
    r2 = 0x060D8F90u;
    r3 = 0x000000E1u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Du;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827936a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 24)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 25)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 55)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 33));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 61)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 35));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 63)) = (uint16_t)r3;
    r1 = r4 + 0x00000025u;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x0000006Cu;
    r0 = ext_08283798(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x0000001Bu;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = r4 + 0x0000000Bu;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000022u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = r4 + 0x00000012u;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000029u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x00000019u;
    r0 = r5 + 0x00000030u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 15));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    r3 = (r3 | sh_lsl(r1, 8u));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    r1 = (r3 | sh_lsl(r1, 16u));
    r0 = ext_081fd6ec(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint32_t)r0;
    r0 = r5;
    r0 = ext_0826bbec(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x0000002Du);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000002Du) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L082792dc;
L082793f2:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + (r3 << 1)));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r0) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r1)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfZ) {
        r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    }
    if (_itfZ) {
        r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + (r3 << 1)));
    }
    if (_itfZ) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint16_t)r1;
    }
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L08279356;
L0827940a:
    { int64_t _d = (int64_t)(r5) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000040u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08279448;
L0827940e:
    r4 = 0x14241518u;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r4 + 48));
    r0 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r4 = (uint32_t)_ea;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08279416:
    if (r0 == 0) goto L08279438;
L08279418:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 118));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    if (r3 == 0) goto L08279442;
L08279420:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1)) = (uint8_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 3)) = (uint8_t)r6;
    r0 = ext_0827161c(r0, r1, r2, r3);
    if (r5 != 0) goto L08279440;
L08279430:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r5;
L08279438:
    r3 = 0x142086D0u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r0;
    goto L08279310;
L08279440:
    r0 = r4;
L08279442:
    r4 = r0;
    r0 = r5;
    goto L08279416;
L08279448:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08279310;
    return r0;
}
