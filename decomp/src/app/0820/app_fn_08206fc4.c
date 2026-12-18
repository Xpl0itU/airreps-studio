/*
 * app_fn_08206fc4 -- S865 stock function at 0x08206fc4 (ledger extent 558 bytes).
 *
 * C conversion (Task DR, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dr.py, 2026-12-15): span 558; standard 128-case seeded differential PASS; generic directed corpora 75/89 compared, zero failures; bespoke corpus (0 cases: walk-shaped: the generic corpora complete only under raised insn caps (gen at 3,000,000; gen2 at 10,000,000 — the 300k failures were cap artefacts, DP's standing note); standard corpus PASS, block coverage full from the generic corpora alone) zero failures; block coverage 28/28.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c232(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t app_fn_08206fc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08206fc4;
L08206fc4:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 24));
    r4 = r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 26));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r0;
    r6 = r12;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = sh_lsl(r6, 0x00000005u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r7 = sh_lsl(r1, 0x00000005u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r9 = r3;
    r0 = 0x00000018u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08206fe0:
    r2 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08207048;
L08206fe6:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r8 = r3;
    lr_ = 0x00000020u;
    r10 = 0x00000018u;
L08206ff4:
    r1 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r12) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (r1)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08207058;
L08206ffa:
    { uint64_t _s = (uint64_t)(r6) + (r7);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000024u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000024u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = r0 + r9;
    r0 = r0 + r2;
    r0 = r0 + r8;
    r3 = 0x00000024u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = r8;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 960)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r7;
    *(volatile uint32_t *)((_frame + 968)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r6;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r0;
    r0 = ext_0820c232(r0, r1, r2, r3);
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    if (r5 != 0) goto L08207084;
L08207024:
    r5 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000040u;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 4);
    r2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 8);
    r3 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 12);
    r5 += 16;
    r4 = (uint32_t)(uintptr_t)(_frame + 896);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = r1;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 8) = r2;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 12) = r3;
    r4 += 16;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 4);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = r1;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338CC0u;
    r3 = *(volatile uint32_t *)((_frame + 956));
    r1 = 0x0606863Du;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x03FFFFF2u;
L08207042:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08207048:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r2 = r2 + sh_lsl(r3, 5u);
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 26));
    r9 = (uint32_t)((int32_t)(int16_t)(r0 & 0xFFFFu) * (int32_t)(int16_t)(r2 & 0xFFFFu) + (int32_t)r9);
    goto L08206fe0;
L08207058:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r11 = r1 + sh_lsl(r3, 5u);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 25));
    r8 = (uint32_t)((int32_t)(int16_t)(lr_ & 0xFFFFu) * (int32_t)(int16_t)(r5 & 0xFFFFu) + (int32_t)r8);
L08207068:
    r1 = r0 & 0xFFu;
    { int64_t _d = (int64_t)(r5) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r1)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08207072;
L0820706e:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L08206ff4;
L08207072:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 28));
    r1 = r1 + sh_lsl(r0, 5u);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 26));
    r2 = (uint32_t)((int32_t)(int16_t)(r10 & 0xFFFFu) * (int32_t)(int16_t)(r1 & 0xFFFFu) + (int32_t)r2);
    goto L08207068;
L08207084:
    r3 = r5 + 0x00000024u;
    r7 = r7 + r3;
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    r3 = r7 + r9;
    r6 = r6 + r3;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = r6 + r8;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r10 = 0x00000000u;
L0820709e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 26));
    r1 = r10 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082070e4;
L082070a8:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082070aa:
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r3 = *(volatile uint8_t *)((_frame + 932));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08207142;
L082070b6:
    r1 = r4;
    r2 = 0x00000024u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 924));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 928));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 944));
    r0 = 0x08338CC0u;
    r1 = 0x06068699u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 25)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 27)) = (uint8_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint32_t)r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r5;
    r3 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4;
    goto L08207042;
L082070e4:
    r3 = *(volatile uint32_t *)((_frame + 924));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r9 = r3 + sh_lsl(r1, 5u);
    r11 = r1 << (0x00000005u & 0xFFu);
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0 + sh_lsl(r1, 5u);
    r8 = 0x00000000u;
    r0 = r9;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 25)) = (uint8_t)r8;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 28)) = (uint32_t)r7;
L08207108:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 26));
    r12 = r8 & 0xFFu;
    { int64_t _d = (int64_t)(r12) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (r2)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08207122;
L08207114:
    r2 = r2 + sh_lsl(r2, 1u);
    r7 = r7 + sh_lsl(r2, 3u);
    r10 = r10 + 0x00000001u;
    goto L0820709e;
L08207122:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 28));
    r2 = r2 + r11;
    r3 = 0x00000018u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 28));
    r12 = r3 * r12;
    r2 = r3;
    r1 = r1 + r12;
    r0 = r0 + r12;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r8 = r8 + 0x00000001u;
    goto L08207108;
L08207142:
    r2 = *(volatile uint32_t *)((_frame + 928));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r8 = r2 + sh_lsl(r3, 5u);
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + sh_lsl(r3, 5u);
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r10 = r3 << (0x00000005u & 0xFFu);
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 26)) = (uint8_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 20)) = (uint32_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 24)) = (uint8_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 28)) = (uint32_t)r6;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r10 = r10 + r3;
    r3 = *(volatile uint32_t *)((_frame + 936));
L08207172:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 25));
    r1 = r7 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0820718a;
L0820717c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 25));
    r6 = r6 + sh_lsl(r3, 5u);
    r3 = *(volatile uint32_t *)((_frame + 932));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L082070aa;
L0820718a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 28));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r11 = r6 + sh_lsl(r1, 5u);
    r3 = sh_lsl(r1, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0 + sh_lsl(r1, 5u);
    r0 = r11;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    r9 = 0x00000000u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 948));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 25)) = (uint8_t)r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 28)) = (uint32_t)r3;
L082071b2:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 26));
    r12 = r9 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r12)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082071ca;
L082071be:
    r2 = r2 + sh_lsl(r2, 1u);
    r3 = r3 + sh_lsl(r2, 3u);
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L08207172;
L082071ca:
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r3 = 0x00000018u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = r3 * r12;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 28));
    r3 = *(volatile uint32_t *)((_frame + 940));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 28));
    r2 = r2 + r3;
    r0 = r0 + r12;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 28));
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r12;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r9 = r9 + 0x00000001u;
    r3 = *(volatile uint32_t *)((_frame + 948));
    goto L082071b2;
    return r0;
}
