/*
 * app_fn_0822b20c -- S865 stock function at 0x0822b20c (ledger extent 574 bytes).
 *
 * C conversion (Task DW, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dw.py, 2026-12-15): span 574; standard seeded differential PASS at the raised 3,000,000-insn standard cap (74 cases compared, 54 skipped where the original itself does not complete within the cap); generic directed corpora 99/84 compared, zero failures; bespoke corpus 6 cases zero failures (AT-parser string cases plus a constructed command table (count word at 0x142353B0 = 1, slot at 0x14235310 pointing at an entry whose +8/+0xc out-params read 0 under the stub model and whose +4 callback is the Thumb address 0x08309261; every successful '#' parse enters the table loop, so all '#' cases carry the table pokes)); block coverage 59/59.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822ae5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822afba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822baa8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306434(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308db0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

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
static inline uint32_t sh_rrx(uint32_t v, uint32_t c)
{   _shc = (int)(v & 1u); return (c << 31) | (v >> 1); }
static inline uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t app_fn_0822b20c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0822b20c;
L0822b20c:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0822b444;
L0822b21a:
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r0;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0831164Cu;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r0;
    r1 = r0 & 0xFFFFu;
    r0 = r4;
    r0 = ext_0822ae5c(r0, r1, r2, r3);
    r3 = 0x08311667u;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r2 = 0x02B2u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0831167Du;
    r0 = 0x08339024u;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r4;
    r0 = ext_08308db0(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 956));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = (r3 & 0x000000DFu);
    { int64_t _d = (int64_t)(r3) - (0x00000041u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000041u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2));
    if (!fZ) goto L0822b25c;
L0822b24e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1));
    r2 = (r2 & 0x000000DFu);
    { int64_t _d = (int64_t)(r2) - (0x00000054u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000054u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822b25c;
L0822b258:
    { int64_t _d = (int64_t)(r3) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0822b262;
L0822b25c:
    { int64_t _d = (int64_t)(r3) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0822b262;
L0822b260:
    if (r3 != 0) goto L0822b27a;
L0822b262:
    r0 = 0x08313347u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x08313347u;
    r0 = ext_0822baa8(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0822b272:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0822b27a:
    r1 = 0x06091237u;
    r0 = 0x08339024u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0822b286:
    r0 = *(volatile uint32_t *)((_frame + 956));
    r1 = *(volatile uint32_t *)((uint8_t *)((_frame + 956)) + 4);
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0822b2a4;
L0822b28e:
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0822b29e;
L0822b292:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
L0822b296:
    r3 = r4 & 0xFFFFu;
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    if (!fC) goto L0822b2be;
L0822b29e:
    r4 = 0xFFFFFFFFu;
    goto L0822b332;
L0822b2a4:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r3));
    { int64_t _d = (int64_t)(r2) - (0x0000003Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000003Du)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0 + r3;
    if (fZ) goto L0822b28e;
L0822b2ae:
    r1 = r2 - 0x00000061u;
    { int64_t _d = (int64_t)(r1) - (0x00000019u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000019u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((!_itfC || _itfZ)) {
        r2 = r2 - 0x00000020u;
    }
    if ((!_itfC || _itfZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r2;
    }
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0822b286;
L0822b2be:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r2));
    r5 = (r5 & 0x000000DFu);
    { int64_t _d = (int64_t)(r5) - (0x00000041u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000041u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822b2d4;
L0822b2c8:
    r2 = r2 + r0;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1));
    r2 = (r2 & 0x000000DFu);
    { int64_t _d = (int64_t)(r2) - (0x00000054u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000054u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0822b2d8;
L0822b2d4:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L0822b296;
L0822b2d8:
    { uint64_t _s = (uint64_t)(r3) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFFFu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r3));
    r4 = r2 - 0x00000023u;
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0822b2f2;
L0822b2e6:
    r4 = r2 - 0x0000002Au;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0822b2f2;
L0822b2ee:
    { int64_t _d = (int64_t)(r2) - (0x0000005Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000005Eu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822b39c;
L0822b2f2:
    r2 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000024u;
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000020u;
    r0 = ext_0822afba(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 964)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r0;
    r2 = *(volatile uint32_t *)((_frame + 956));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r0));
    r4 = r0 ? (uint32_t)__builtin_clz(r0) : 32u;
    r4 = sh_lsr(r4, 0x00000005u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x0000003Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x00000000u - r4;
    if (!fZ) goto L0822b354;
L0822b310:
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = r0 & 0xFFFFu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r0));
    { int64_t _d = (int64_t)(r2) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Du)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0822b398;
L0822b31a:
    r3 = 0x2401u;
    r3 = sh_lsr(r3, r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _res = (r3 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!_itfZ) {
        r3 = 0x00000000u;
    }
L0822b328:
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfZ) {
        r3 = 0x00000004u;
    }
L0822b32c:
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r0;
    *(volatile uint8_t *)((_frame + 972)) = (uint8_t)r3;
L0822b332:
    r1 = 0x06091272u;
    r0 = 0x08339024u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822b3ee;
L0822b342:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = 0x142353B0u;
    r9 = 0x14235310u;
    r5 = r6;
    r4 = 0xFFFFFFFFu;
    goto L0822b3da;
L0822b354:
    { int64_t _d = (int64_t)(r3) - (0x0000003Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822b37c;
L0822b358:
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFFFu;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r3));
    { int64_t _d = (int64_t)(r1) - (0x0000003Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000003Fu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822b392;
L0822b362:
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = r0 & 0xFFFFu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r0));
    { int64_t _d = (int64_t)(r2) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Du)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0822b398;
L0822b36c:
    r3 = 0x2401u;
    r3 = sh_lsr(r3, r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _res = (r3 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!_itfZ) {
        r3 = 0x00000003u;
    }
    goto L0822b328;
L0822b37c:
    { int64_t _d = (int64_t)(r3) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0822b398;
L0822b380:
    r2 = 0x2401u;
    r3 = r2 >> (r3 & 0xFFu);
    _res = (r3 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!_itfZ) {
        r3 = 0x00000001u;
    }
    goto L0822b328;
L0822b392:
    r0 = r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0822b32c;
L0822b398:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0822b32c;
L0822b39c:
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r4 = 0x2401u;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0822b3a4:
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822b3b0;
L0822b3a8:
    *(volatile uint32_t *)((_frame + 964)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r3;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0822b332;
L0822b3b0:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r3));
    { int64_t _d = (int64_t)(r2) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Du)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0822b3be;
L0822b3b6:
    r2 = r4 >> (r2 & 0xFFu);
    r2 = sh_lsl(r2, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0822b3a8;
L0822b3be:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0822b3a4;
L0822b3c2:
    r3 = r9 + sh_lsl(r7, 3u);
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    if (r4 == 0) goto L0822b3e4;
L0822b3cc:
    r8 = 0x00000000u;
L0822b3d0:
    r2 = r8 & 0xFFFFu;
    { int64_t _d = (int64_t)(r2) - (r11);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r11)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0822b410;
L0822b3d8:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
L0822b3da:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r7 = r6 & 0xFFFFu;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0822b3c2;
L0822b3e4:
    if (r5 == 0) goto L0822b3ee;
L0822b3e6:
    if (r4 != 0) goto L0822b3ee;
L0822b3e8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000000Cu;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L0822b3ee:
    r1 = 0x060912B0u;
    r0 = 0x08339024u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0822b272;
L0822b400:
    r0 = 0x083127E1u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x083127E1u;
    r0 = ext_0822baa8(r0, r1, r2, r3);
    goto L0822b272;
L0822b410:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + (r7 << 3)));
    r1 = *(volatile uint32_t *)((_frame + 976));
    r5 = r3 + sh_lsl(r2, 4u);
    r0 = sh_lsl(r2, 0x00000004u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0822b42a;
L0822b422:
    r8 = r8 + 0x00000001u;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0822b3d0;
L0822b42a:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r1 = *(volatile uint32_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822b422;
L0822b432:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r0));
    r2 = *(volatile uint32_t *)((_frame + 964));
    r0 = *(volatile uint32_t *)((_frame + 956));
    r0 = ext_08306434(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0822b422;
L0822b440:
    r4 = r0;
    goto L0822b3d8;
L0822b444:
    r4 = 0xFFFFFFFFu;
    goto L0822b272;
    return r0;
}
