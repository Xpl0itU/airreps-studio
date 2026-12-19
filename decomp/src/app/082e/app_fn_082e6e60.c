/*
 * app_fn_082e6e60 -- S865 stock function at 0x082e6e60.
 *
 * C conversion (Task FM, 2026-12-19) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (verify_ej.py, full chain, fresh Task FM run,
 * 2026-12-19): standard seeded differential PASS (128 cases);
 * generic directed corpora 148+96 compared, zero failures;
 * bespoke corpus 14 compared, zero failures; block coverage
 * 17/17 (full).
 * Task FL left this record at 16/17, blocked on bespoke
 * case 3 (scratch writes differ). Task FM convicted the
 * divergence as a GENERATOR defect: gen_band's Task FH
 * qdadd/qdsub render doubled the FIRST source operand;
 * the architecture doubles the SECOND (QDADD Rd, Rm, Rn =
 * sat(Rm + sat(2*Rn)); QDSUB = sat(Rm - sat(2*Rn))) --
 * proven on Unicorn with distinguishing inputs (Rm=0x8000,
 * Rn=0x10000 -> 0x28000, not 0x20000) and on this record's
 * own trace (qdadd sl, r6=#0x8000, sl at 0x082e72da: the
 * original's post-asr halfword is 0, the doubled-Rm render
 * produced 1). Render fixed in gen_band; census: this is
 * the only S865 ledger record whose span contains a
 * qdadd/qdsub, so no promoted proof was exposed to the
 * defect. With the fix, case 3 and the full bespoke corpus
 * compare clean and the sole uncovered block 0x082e74de
 * is covered.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>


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
uint32_t app_fn_082e6e60(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082e6e60;
L082e6e60:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = r11;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 876)) = (uint32_t)r0;
    if (fZ) goto L082e6e76;
L082e6e6e:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    r11 = *(uint32_t *)(_frame + 1020);
    return r0;
L082e6e76:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082e6e6e;
L082e6e7e:
    r2 = *(volatile uint32_t *)((_frame + 876));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r1;
    r4 = r2;
    r3 = r2 + 0x00000018u;
    r1 = *(volatile uint32_t *)((_frame + 904));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r4 += 14;
    r0 = *(volatile uint32_t *)((_frame + 920));
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r4;
    r1 = sh_lsl(r1, 0x00000004u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r6;
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r6;
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r1;
    r4 = *(volatile uint32_t *)((_frame + 876));
    r6 = *(volatile uint32_t *)((_frame + 876));
    r11 = *(volatile uint32_t *)((_frame + 876));
    r0 = *(volatile uint32_t *)((_frame + 876));
    r1 = *(volatile uint32_t *)((_frame + 876));
    { uint64_t _s = (uint64_t)(r2) + (0x0000000Au);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x0000000Au) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r11 = r11 + 0x0000008Cu;
    { uint64_t _s = (uint64_t)(r0) + (0x00000088u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000088u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000084u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000084u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 884)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r6;
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r11;
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 764)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)((_frame + 876));
    r4 = *(volatile uint32_t *)((_frame + 876));
    r6 = *(volatile uint32_t *)((_frame + 876));
    r11 = *(volatile uint32_t *)((_frame + 876));
    r0 = *(volatile uint32_t *)((_frame + 876));
    r1 = *(volatile uint32_t *)((_frame + 876));
    { uint64_t _s = (uint64_t)(r2) + (0x00000080u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000080u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x0000007Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000007Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x00000078u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000078u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r11 = r11 + 0x00000074u;
    { uint64_t _s = (uint64_t)(r0) + (0x00000070u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000070u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x0000006Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000006Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)((_frame + 756)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 744)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 752)) = (uint32_t)r6;
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r11;
    *(volatile uint32_t *)((_frame + 748)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 760)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)((_frame + 876));
    r4 = *(volatile uint32_t *)((_frame + 876));
    r6 = *(volatile uint32_t *)((_frame + 876));
    r11 = *(volatile uint32_t *)((_frame + 876));
    r0 = *(volatile uint32_t *)((_frame + 876));
    r1 = *(volatile uint32_t *)((_frame + 876));
    { uint64_t _s = (uint64_t)(r2) + (0x00000068u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000068u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000064u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000064u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x00000060u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000060u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r11 = r11 + 0x0000005Cu;
    { uint64_t _s = (uint64_t)(r0) + (0x00000058u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000058u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 780)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 788)) = (uint32_t)r6;
    *(volatile uint32_t *)((_frame + 792)) = (uint32_t)r11;
    *(volatile uint32_t *)((_frame + 796)) = (uint32_t)r0;
    r2 = *(volatile uint32_t *)((_frame + 876));
    r4 = *(volatile uint32_t *)((_frame + 876));
    r6 = *(volatile uint32_t *)((_frame + 876));
    r11 = *(volatile uint32_t *)((_frame + 876));
    r0 = *(volatile uint32_t *)((_frame + 876));
    { uint64_t _s = (uint64_t)(r1) + (0x00000054u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000054u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x00000050u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000050u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x0000004Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000004Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r11 = r11 + 0x00000044u;
    { uint64_t _s = (uint64_t)(r0) + (0x00000040u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000040u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 800)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 804)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r6;
    *(volatile uint32_t *)((_frame + 816)) = (uint32_t)r11;
    *(volatile uint32_t *)((_frame + 820)) = (uint32_t)r0;
    r1 = *(volatile uint32_t *)((_frame + 876));
    r2 = *(volatile uint32_t *)((_frame + 876));
    r4 = *(volatile uint32_t *)((_frame + 876));
    r6 = *(volatile uint32_t *)((_frame + 876));
    r11 = *(volatile uint32_t *)((_frame + 876));
    r0 = *(volatile uint32_t *)((_frame + 876));
    { uint64_t _s = (uint64_t)(r1) + (0x0000003Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000003Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x00000038u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000038u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000034u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000034u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x00000030u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000030u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r11 = r11 + 0x0000002Cu;
    { uint64_t _s = (uint64_t)(r0) + (0x00000028u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000028u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 824)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 828)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 832)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 836)) = (uint32_t)r6;
    *(volatile uint32_t *)((_frame + 840)) = (uint32_t)r11;
    *(volatile uint32_t *)((_frame + 844)) = (uint32_t)r0;
    r2 = *(volatile uint32_t *)((_frame + 876));
    r1 = *(volatile uint32_t *)((_frame + 876));
    r4 = *(volatile uint32_t *)((_frame + 876));
    r6 = *(volatile uint32_t *)((_frame + 876));
    { uint64_t _s = (uint64_t)(r2) + (0x0000001Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x0000001Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000024u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000024u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r2;
    { uint64_t _s = (uint64_t)(r4) + (0x00000014u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000014u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r2 = *(volatile uint32_t *)((_frame + 904));
    *(volatile uint32_t *)((_frame + 848)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r6;
L082e6f84:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = *(volatile uint32_t *)((_frame + 924));
    if ((fZ || (fN != fV))) goto L082e73b4;
L082e6f8e:
    r11 = *(volatile uint32_t *)((_frame + 876));
    r1 = *(volatile uint32_t *)((_frame + 912));
    r4 = *(volatile uint32_t *)((_frame + 912));
    r0 = *(volatile uint32_t *)((_frame + 912));
    r3 = r11 + 0x00000348u;
    r12 = r11;
    r2 = r11 + 0x00000328u;
    r1 = r1 + r3;
    r12 = r12 + r4;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + r2;
    *(volatile uint32_t *)((_frame + 740)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)((_frame + 920));
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r0;
    r3 = r12;
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r1;
    r12 = r8;
    *(volatile uint32_t *)((_frame + 736)) = (uint32_t)r2;
    r8 = r3;
L082e6fba:
    r6 = *(volatile uint32_t *)((_frame + 776));
    r11 = *(volatile uint32_t *)((_frame + 772));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 808));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 808));
    r0 = *(volatile uint32_t *)((_frame + 764));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 960)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 964)) = (uint32_t)r3;
    r1 = *(volatile uint32_t *)((_frame + 756));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 808));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 808));
    r4 = *(volatile uint32_t *)((_frame + 752));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 956)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 744));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 952)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 808));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 808));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 808)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 808)) = (uint32_t)r3;
    r6 = *(volatile uint32_t *)((_frame + 768));
    r11 = *(volatile uint32_t *)((_frame + 748));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 808));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 808));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 808)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 808)) = (uint32_t)r3;
    r0 = *(volatile uint32_t *)((_frame + 760));
    r1 = *(volatile uint32_t *)((_frame + 780));
    r4 = *(volatile uint32_t *)((_frame + 744));
    r6 = *(volatile uint32_t *)((_frame + 752));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 808));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 808));
    r11 = *(volatile uint32_t *)((_frame + 784));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 808)) = (uint32_t)r2;
    r0 = *(volatile uint32_t *)((_frame + 788));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 808)) = (uint32_t)r3;
    r1 = *(volatile uint32_t *)((_frame + 768));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 808));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 808));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 808)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 748));
    r4 = *(volatile uint32_t *)((_frame + 796));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 808)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 792));
    r6 = *(volatile uint32_t *)((_frame + 760));
    r11 = *(volatile uint32_t *)((_frame + 780));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 808));
    r0 = *(volatile uint32_t *)((_frame + 800));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 808));
    r1 = *(volatile uint32_t *)((_frame + 804));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 808)) = (uint32_t)r2;
    r4 = *(volatile uint32_t *)((_frame + 784));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 808)) = (uint32_t)r3;
    r6 = *(volatile uint32_t *)((_frame + 788));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 808));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 808));
    r11 = *(volatile uint32_t *)((_frame + 808));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 808)) = (uint32_t)r2;
    r0 = *(volatile uint32_t *)((_frame + 812));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 808)) = (uint32_t)r3;
    r1 = *(volatile uint32_t *)((_frame + 792));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 808));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 808));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 808)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 796));
    r4 = *(volatile uint32_t *)((_frame + 820));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 808)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 816));
    r6 = *(volatile uint32_t *)((_frame + 800));
    r11 = *(volatile uint32_t *)((_frame + 804));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 808));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 808));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 808)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 808)) = (uint32_t)r3;
    r0 = *(volatile uint32_t *)((_frame + 824));
    r1 = *(volatile uint32_t *)((_frame + 828));
    r4 = *(volatile uint32_t *)((_frame + 808));
    r6 = *(volatile uint32_t *)((_frame + 812));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 808));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 808));
    r11 = *(volatile uint32_t *)((_frame + 832));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 808)) = (uint32_t)r2;
    r0 = *(volatile uint32_t *)((_frame + 836));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 808)) = (uint32_t)r3;
    r1 = *(volatile uint32_t *)((_frame + 816));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 808));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 808));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 808)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 820));
    r4 = *(volatile uint32_t *)((_frame + 844));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 808)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 840));
    r6 = *(volatile uint32_t *)((_frame + 824));
    r11 = *(volatile uint32_t *)((_frame + 828));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 808));
    r0 = *(volatile uint32_t *)((_frame + 848));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 808));
    r1 = *(volatile uint32_t *)((_frame + 832));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 808)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 808)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 808));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 840));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 808)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 836));
    r4 = *(volatile uint32_t *)((_frame + 856));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 808)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 852));
    r6 = *(volatile uint32_t *)((_frame + 840));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 808));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 808));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 808)) = (uint32_t)r2;
    r11 = *(volatile uint32_t *)((_frame + 844));
    r0 = *(volatile uint32_t *)((_frame + 860));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 808)) = (uint32_t)r3;
    r1 = *(volatile uint32_t *)((_frame + 864));
    r4 = *(volatile uint32_t *)((_frame + 848));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 808));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 808));
    r6 = *(volatile uint32_t *)((_frame + 852));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 808)) = (uint32_t)r3;
    r11 = *(volatile uint32_t *)((_frame + 856));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 820));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 816));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 840)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 808)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 808)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 812));
    r1 = *(volatile uint32_t *)((_frame + 904));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 808));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 808)) = (uint32_t)r2;
    r0 = *(volatile uint32_t *)((_frame + 864));
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 808)) = (uint32_t)r3;
    if (fZ) goto L082e74de;
L082e7168:
    r0 = *(volatile uint32_t *)((_frame + 880));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 2));
    r1 = *(volatile uint32_t *)((_frame + 888));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 808)) = (uint16_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 820)) = (uint16_t)r3;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 4));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 6));
    r4 = *(volatile uint32_t *)((_frame + 884));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 808)) = (uint16_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 816)) = (uint16_t)r3;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 8));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 10));
    r6 = *(volatile uint32_t *)((_frame + 892));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 808)) = (uint16_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 812)) = (uint16_t)r3;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 12));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 14));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 808)) = (uint16_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 808)) = (uint16_t)r3;
L082e71b0:
    r2 = 0x0833174Cu;
    r3 = *(volatile uint32_t *)((_frame + 896));
    r7 = *(volatile uint32_t *)((_frame + 900));
    r1 = (uint32_t)(uintptr_t)(_frame + 680) + 0x00000100u;
L082e71b8:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 32));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 96));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r9 = (uint32_t)((int32_t)(int16_t)(r0 & 0xFFFFu) * (int32_t)(int16_t)(r6 & 0xFFFFu));
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r6 = (uint32_t)((int32_t)(int16_t)(r0 >> 16) * (int32_t)(int16_t)(r6 >> 16));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 32));
    r9 = (uint32_t)((int32_t)(int16_t)(r4 & 0xFFFFu) * (int32_t)(int16_t)(r0 & 0xFFFFu) + (int32_t)r9);
    r4 = (uint32_t)((int32_t)(int16_t)(r4 >> 16) * (int32_t)(int16_t)(r0 >> 16) + (int32_t)r6);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 60));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 64));
    r4 = (uint32_t)((int32_t)(int16_t)(r6 >> 16) * (int32_t)(int16_t)(r0 >> 16) + (int32_t)r4);
    r9 = (uint32_t)((int32_t)(int16_t)(r6 & 0xFFFFu) * (int32_t)(int16_t)(r0 & 0xFFFFu) + (int32_t)r9);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 96));
    r6 = (uint32_t)((int32_t)(int16_t)(r5 & 0xFFFFu) * (int32_t)(int16_t)(r0 & 0xFFFFu) + (int32_t)r9);
    r5 = (uint32_t)((int32_t)(int16_t)(r5 >> 16) * (int32_t)(int16_t)(r0 >> 16) + (int32_t)r4);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 124));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 128));
    r6 = (uint32_t)((int32_t)(int16_t)(r0 & 0xFFFFu) * (int32_t)(int16_t)(r4 & 0xFFFFu) + (int32_t)r6);
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = (uint32_t)((int32_t)r6 >> (0x00000003u & 0xFFu));
    r0 = (uint32_t)((int32_t)(int16_t)(r0 >> 16) * (int32_t)(int16_t)(r4 >> 16) + (int32_t)r5);
    r0 = (uint32_t)((int32_t)r0 >> (0x00000003u & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -8)) = (uint32_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + -4)) = (uint32_t)r0;
    r2 = r2 + 0x00000004u;
    r1 = r1 + 0x00000008u;
    if (!fZ) goto L082e71b8;
L082e7214:
    r0 = *(volatile uint32_t *)((_frame + 928));
    r1 = *(volatile uint32_t *)((_frame + 960));
    r2 = *(volatile uint32_t *)((_frame + 932));
    r3 = *(volatile uint32_t *)((_frame + 956));
    *(volatile uint32_t *)((_frame + 724)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)((_frame + 940));
    r4 = *(volatile uint32_t *)((_frame + 936));
    r6 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint32_t *)((_frame + 720)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 712)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 708)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)((_frame + 964));
    r3 = *(volatile uint32_t *)((_frame + 988));
    *(volatile uint32_t *)((_frame + 692)) = (uint32_t)r0;
    r1 = *(volatile uint32_t *)((_frame + 944));
    r0 = *(volatile uint32_t *)((_frame + 948));
    *(volatile uint32_t *)((_frame + 700)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 696)) = (uint32_t)r6;
    *(volatile uint32_t *)((_frame + 732)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 728)) = (uint32_t)r3;
    r4 = *(volatile uint32_t *)((_frame + 968));
    r6 = *(volatile uint32_t *)((_frame + 972));
    r9 = *(volatile uint32_t *)((_frame + 984));
    r7 = *(volatile uint32_t *)((_frame + 980));
    r3 = 0x083317ECu;
    r2 = 0x0833182Cu;
    r5 = *(volatile uint32_t *)((_frame + 736));
    *(volatile uint32_t *)((_frame + 868)) = (uint32_t)r12;
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r8;
    *(volatile uint32_t *)((_frame + 716)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 704)) = (uint32_t)r6;
    r12 = r1;
    r8 = r0;
L082e725c:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r4 = *(volatile uint32_t *)((_frame + 724));
    r6 = (uint32_t)(((int64_t)(int32_t)r4 * (int32_t)(int16_t)(r1 & 0xFFFFu)) >> 16);
    r4 = *(volatile uint32_t *)((_frame + 720));
    r6 = (uint32_t)((int32_t)r6 + (int32_t)(((int64_t)(int32_t)r4 * (int32_t)(int16_t)(r1 & 0xFFFFu)) >> 16));
    r4 = *(volatile uint32_t *)((_frame + 728));
    r4 = (uint32_t)(((int64_t)(int32_t)r4 * (int32_t)(int16_t)(r10 >> 16)) >> 16);
    *(volatile uint32_t *)((_frame + 688)) = (uint32_t)r4;
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r4 = *(volatile uint32_t *)((_frame + 712));
    r6 = (uint32_t)((int32_t)r6 + (int32_t)(((int64_t)(int32_t)r4 * (int32_t)(int16_t)(r1 >> 16)) >> 16));
    r4 = *(volatile uint32_t *)((_frame + 708));
    r6 = (uint32_t)((int32_t)r6 + (int32_t)(((int64_t)(int32_t)r4 * (int32_t)(int16_t)(r1 >> 16)) >> 16));
    r1 = *(volatile uint32_t *)((_frame + 700));
    r4 = *(volatile uint32_t *)((_frame + 696));
    r6 = (uint32_t)((int32_t)r6 + (int32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r0 & 0xFFFFu)) >> 16));
    r1 = *(volatile uint32_t *)((_frame + 692));
    r6 = (uint32_t)((int32_t)r6 + (int32_t)(((int64_t)(int32_t)r4 * (int32_t)(int16_t)(r0 & 0xFFFFu)) >> 16));
    r4 = *(volatile uint32_t *)((_frame + 732));
    r6 = (uint32_t)((int32_t)r6 + (int32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r0 >> 16)) >> 16));
    r1 = (uint32_t)(((int64_t)(int32_t)r9 * (int32_t)(int16_t)(r11 & 0xFFFFu)) >> 16);
    r0 = (uint32_t)((int32_t)r6 + (int32_t)(((int64_t)(int32_t)r8 * (int32_t)(int16_t)(r0 >> 16)) >> 16));
    r6 = *(volatile uint32_t *)((_frame + 688));
    r0 = (uint32_t)((int32_t)r0 + (int32_t)(((int64_t)(int32_t)r12 * (int32_t)(int16_t)(r10 & 0xFFFFu)) >> 16));
    r0 = (uint32_t)((int32_t)r0 + (int32_t)(((int64_t)(int32_t)r4 * (int32_t)(int16_t)(r10 >> 16)) >> 16));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r10 = (uint32_t)(((int64_t)(int32_t)r7 * (int32_t)(int16_t)(r11 >> 16)) >> 16);
    { int32_t a = (int32_t)r0; int32_t b = (int32_t)r6; int64_t _q = (int64_t)a - (int64_t)b; r0 = _q > 2147483647 ? 0x7FFFFFFFu : _q < -2147483647 - 1 ? 0x80000000u : (uint32_t)_q; }
    r6 = *(volatile uint32_t *)((_frame + 716));
    r0 = (uint32_t)((int32_t)r0 + (int32_t)(((int64_t)(int32_t)r6 * (int32_t)(int16_t)(r11 & 0xFFFFu)) >> 16));
    { int32_t a = (int32_t)r0; int32_t b = (int32_t)r1; int64_t _q = (int64_t)a - (int64_t)b; r6 = _q > 2147483647 ? 0x7FFFFFFFu : _q < -2147483647 - 1 ? 0x80000000u : (uint32_t)_q; }
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r1 = *(volatile uint32_t *)((_frame + 704));
    r6 = (uint32_t)((int32_t)r6 + (int32_t)(((int64_t)(int32_t)r1 * (int32_t)(int16_t)(r11 >> 16)) >> 16));
    { int32_t a = (int32_t)r6; int32_t b = (int32_t)r10; int64_t _q = (int64_t)a - (int64_t)b; r10 = _q > 2147483647 ? 0x7FFFFFFFu : _q < -2147483647 - 1 ? 0x80000000u : (uint32_t)_q; }
    r6 = 0x00008000u;
    { int32_t a = (int32_t)r10; int32_t b = (int32_t)r10; int64_t _q = (int64_t)a + (int64_t)b; r10 = _q > 2147483647 ? 0x7FFFFFFFu : _q < -2147483647 - 1 ? 0x80000000u : (uint32_t)_q; }
    { int32_t a = (int32_t)r10; int32_t b = (int32_t)r10; int64_t _q = (int64_t)a + (int64_t)b; r10 = _q > 2147483647 ? 0x7FFFFFFFu : _q < -2147483647 - 1 ? 0x80000000u : (uint32_t)_q; }
    { int32_t a = (int32_t)r6; int32_t b = (int32_t)r10; int64_t _d = 2 * (int64_t)(int32_t)r10; b = _d > 2147483647 ? 0x7FFFFFFFu : _d < -2147483647 - 1 ? 0x80000000u : (uint32_t)_d; int64_t _q = (int64_t)a + (int64_t)b; r10 = _q > 2147483647 ? 0x7FFFFFFFu : _q < -2147483647 - 1 ? 0x80000000u : (uint32_t)_q; }
    r6 = *(volatile uint32_t *)((_frame + 724));
    r11 = (uint32_t)(((int64_t)(int32_t)r6 * (int32_t)(int16_t)(r4 & 0xFFFFu)) >> 16);
    r6 = *(volatile uint32_t *)((_frame + 720));
    r11 = (uint32_t)((int32_t)r11 + (int32_t)(((int64_t)(int32_t)r6 * (int32_t)(int16_t)(r4 & 0xFFFFu)) >> 16));
    r6 = *(volatile uint32_t *)((_frame + 712));
    r11 = (uint32_t)((int32_t)r11 + (int32_t)(((int64_t)(int32_t)r6 * (int32_t)(int16_t)(r4 >> 16)) >> 16));
    r6 = *(volatile uint32_t *)((_frame + 708));
    r4 = (uint32_t)((int32_t)r11 + (int32_t)(((int64_t)(int32_t)r6 * (int32_t)(int16_t)(r4 >> 16)) >> 16));
    r6 = *(volatile uint32_t *)((_frame + 700));
    r4 = (uint32_t)((int32_t)r4 + (int32_t)(((int64_t)(int32_t)r6 * (int32_t)(int16_t)(r0 & 0xFFFFu)) >> 16));
    r6 = *(volatile uint32_t *)((_frame + 696));
    r4 = (uint32_t)((int32_t)r4 + (int32_t)(((int64_t)(int32_t)r6 * (int32_t)(int16_t)(r0 & 0xFFFFu)) >> 16));
    r6 = *(volatile uint32_t *)((_frame + 692));
    r4 = (uint32_t)((int32_t)r4 + (int32_t)(((int64_t)(int32_t)r6 * (int32_t)(int16_t)(r0 >> 16)) >> 16));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r0 = (uint32_t)((int32_t)r4 + (int32_t)(((int64_t)(int32_t)r8 * (int32_t)(int16_t)(r0 >> 16)) >> 16));
    r4 = *(volatile uint32_t *)((_frame + 728));
    r4 = (uint32_t)(((int64_t)(int32_t)r4 * (int32_t)(int16_t)(r6 >> 16)) >> 16);
    *(volatile uint32_t *)((_frame + 688)) = (uint32_t)r4;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 12));
    r0 = (uint32_t)((int32_t)r0 + (int32_t)(((int64_t)(int32_t)r12 * (int32_t)(int16_t)(r6 & 0xFFFFu)) >> 16));
    r4 = *(volatile uint32_t *)((_frame + 732));
    r11 = (uint32_t)(((int64_t)(int32_t)r9 * (int32_t)(int16_t)(r1 & 0xFFFFu)) >> 16);
    r4 = (uint32_t)((int32_t)r0 + (int32_t)(((int64_t)(int32_t)r4 * (int32_t)(int16_t)(r6 >> 16)) >> 16));
    r0 = *(volatile uint32_t *)((_frame + 688));
    { int32_t a = (int32_t)r4; int32_t b = (int32_t)r0; int64_t _q = (int64_t)a - (int64_t)b; r6 = _q > 2147483647 ? 0x7FFFFFFFu : _q < -2147483647 - 1 ? 0x80000000u : (uint32_t)_q; }
    r4 = (uint32_t)(((int64_t)(int32_t)r7 * (int32_t)(int16_t)(r1 >> 16)) >> 16);
    r0 = *(volatile uint32_t *)((_frame + 716));
    r6 = (uint32_t)((int32_t)r6 + (int32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r1 & 0xFFFFu)) >> 16));
    r0 = *(volatile uint32_t *)((_frame + 704));
    { int32_t a = (int32_t)r6; int32_t b = (int32_t)r11; int64_t _q = (int64_t)a - (int64_t)b; r6 = _q > 2147483647 ? 0x7FFFFFFFu : _q < -2147483647 - 1 ? 0x80000000u : (uint32_t)_q; }
    r6 = (uint32_t)((int32_t)r6 + (int32_t)(((int64_t)(int32_t)r0 * (int32_t)(int16_t)(r1 >> 16)) >> 16));
    { int32_t a = (int32_t)r6; int32_t b = (int32_t)r4; int64_t _q = (int64_t)a - (int64_t)b; r6 = _q > 2147483647 ? 0x7FFFFFFFu : _q < -2147483647 - 1 ? 0x80000000u : (uint32_t)_q; }
    r4 = 0x0833182Cu;
    { int32_t a = (int32_t)r6; int32_t b = (int32_t)r6; int64_t _q = (int64_t)a + (int64_t)b; r6 = _q > 2147483647 ? 0x7FFFFFFFu : _q < -2147483647 - 1 ? 0x80000000u : (uint32_t)_q; }
    { uint64_t _s = (uint64_t)(r3) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r10 = (uint32_t)((int32_t)r10 >> (0x00000010u & 0xFFu));
    { int32_t a = (int32_t)r6; int32_t b = (int32_t)r6; int64_t _q = (int64_t)a + (int64_t)b; r6 = _q > 2147483647 ? 0x7FFFFFFFu : _q < -2147483647 - 1 ? 0x80000000u : (uint32_t)_q; }
    r1 = 0x00008000u;
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int32_t a = (int32_t)r1; int32_t b = (int32_t)r6; int64_t _d = 2 * (int64_t)(int32_t)r6; b = _d > 2147483647 ? 0x7FFFFFFFu : _d < -2147483647 - 1 ? 0x80000000u : (uint32_t)_d; int64_t _q = (int64_t)a + (int64_t)b; r6 = _q > 2147483647 ? 0x7FFFFFFFu : _q < -2147483647 - 1 ? 0x80000000u : (uint32_t)_q; }
    r6 = (uint32_t)((int32_t)r6 >> (0x00000010u & 0xFFu));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + -4)) = (uint16_t)r10;
    r2 = r2 + 0x00000010u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + -2)) = (uint16_t)r6;
    r5 = r5 + 0x00000004u;
    if (!fZ) goto L082e725c;
L082e7376:
    r6 = *(volatile uint32_t *)((_frame + 876));
    r11 = *(volatile uint32_t *)((_frame + 740));
    r1 = *(volatile uint32_t *)((_frame + 736));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r12 = *(volatile uint32_t *)((_frame + 868));
    r0 = *(volatile uint32_t *)((_frame + 908));
    r8 = *(volatile uint32_t *)((_frame + 872));
    r11 = r11 + 0x00000001u;
    { uint64_t _s = (uint64_t)(r1) + (0x00000020u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000020u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r3) - (r11);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r11)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 740)) = (uint32_t)r11;
    r12 = r12 + r0;
    *(volatile uint32_t *)((_frame + 736)) = (uint32_t)r1;
    if ((!fZ && (fN == fV))) goto L082e6fba;
L082e739e:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    goto L082e73b4;
L082e73b4:
    r4 = *(volatile uint32_t *)((_frame + 916));
    r6 = *(volatile uint32_t *)((_frame + 912));
    r11 = *(volatile uint32_t *)((_frame + 880));
    r0 = *(volatile uint32_t *)((_frame + 888));
    r1 = *(volatile uint32_t *)((_frame + 884));
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r6;
    r4 = *(volatile uint32_t *)((_frame + 892));
    r6 = *(volatile uint32_t *)((_frame + 924));
    r11 = r11 + 0x000000A0u;
    { uint64_t _s = (uint64_t)(r0) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r11;
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r0;
    r11 = *(volatile uint32_t *)((_frame + 920));
    r0 = *(volatile uint32_t *)((_frame + 776));
    *(volatile uint32_t *)((_frame + 884)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r4;
    r1 = *(volatile uint32_t *)((_frame + 772));
    r4 = *(volatile uint32_t *)((_frame + 764));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r6;
    r6 = *(volatile uint32_t *)((_frame + 756));
    r11 = r11 + 0x00000010u;
    { uint64_t _s = (uint64_t)(r0) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r11;
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r0;
    r11 = *(volatile uint32_t *)((_frame + 744));
    r0 = *(volatile uint32_t *)((_frame + 752));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 764)) = (uint32_t)r4;
    r1 = *(volatile uint32_t *)((_frame + 768));
    r4 = *(volatile uint32_t *)((_frame + 748));
    *(volatile uint32_t *)((_frame + 756)) = (uint32_t)r6;
    r6 = *(volatile uint32_t *)((_frame + 760));
    r11 = r11 + 0x000000A0u;
    { uint64_t _s = (uint64_t)(r0) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)((_frame + 744)) = (uint32_t)r11;
    *(volatile uint32_t *)((_frame + 752)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 748)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 760)) = (uint32_t)r6;
    r11 = *(volatile uint32_t *)((_frame + 780));
    r0 = *(volatile uint32_t *)((_frame + 784));
    r1 = *(volatile uint32_t *)((_frame + 788));
    r4 = *(volatile uint32_t *)((_frame + 792));
    r6 = *(volatile uint32_t *)((_frame + 796));
    r11 = r11 + 0x000000A0u;
    { uint64_t _s = (uint64_t)(r0) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 780)) = (uint32_t)r11;
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r0;
    r11 = *(volatile uint32_t *)((_frame + 800));
    r0 = *(volatile uint32_t *)((_frame + 804));
    { uint64_t _s = (uint64_t)(r1) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r11 = r11 + 0x000000A0u;
    { uint64_t _s = (uint64_t)(r0) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 788)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 792)) = (uint32_t)r4;
    r1 = *(volatile uint32_t *)((_frame + 808));
    r4 = *(volatile uint32_t *)((_frame + 812));
    *(volatile uint32_t *)((_frame + 796)) = (uint32_t)r6;
    *(volatile uint32_t *)((_frame + 800)) = (uint32_t)r11;
    r6 = *(volatile uint32_t *)((_frame + 816));
    r11 = *(volatile uint32_t *)((_frame + 820));
    *(volatile uint32_t *)((_frame + 804)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)((_frame + 824));
    { uint64_t _s = (uint64_t)(r1) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r11 = r11 + 0x000000A0u;
    { uint64_t _s = (uint64_t)(r0) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r4;
    r1 = *(volatile uint32_t *)((_frame + 828));
    r4 = *(volatile uint32_t *)((_frame + 832));
    *(volatile uint32_t *)((_frame + 816)) = (uint32_t)r6;
    *(volatile uint32_t *)((_frame + 820)) = (uint32_t)r11;
    r6 = *(volatile uint32_t *)((_frame + 836));
    r11 = *(volatile uint32_t *)((_frame + 840));
    *(volatile uint32_t *)((_frame + 824)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)((_frame + 844));
    { uint64_t _s = (uint64_t)(r1) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r11 = r11 + 0x000000A0u;
    { uint64_t _s = (uint64_t)(r0) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 828)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 832)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 836)) = (uint32_t)r6;
    *(volatile uint32_t *)((_frame + 840)) = (uint32_t)r11;
    *(volatile uint32_t *)((_frame + 844)) = (uint32_t)r0;
    r1 = *(volatile uint32_t *)((_frame + 848));
    r4 = *(volatile uint32_t *)((_frame + 852));
    r6 = *(volatile uint32_t *)((_frame + 856));
    r11 = *(volatile uint32_t *)((_frame + 860));
    r0 = *(volatile uint32_t *)((_frame + 864));
    { uint64_t _s = (uint64_t)(r1) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)((_frame + 848)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)((_frame + 916));
    { uint64_t _s = (uint64_t)(r4) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r11 = r11 + 0x000000A0u;
    { uint64_t _s = (uint64_t)(r0) + (0x000000A0u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x000000A0u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r6;
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r11;
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r0;
    if ((fN != fV)) goto L082e6f84;
L082e74d6:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    r11 = *(uint32_t *)(_frame + 1020);
    return r0;
L082e74de:
    r2 = *(volatile uint32_t *)((_frame + 880));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 808)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 820)) = (uint16_t)r3;
    r4 = *(volatile uint32_t *)((_frame + 888));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 8));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 808)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 12));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 816)) = (uint16_t)r3;
    r6 = *(volatile uint32_t *)((_frame + 884));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 16));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 808)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 20));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 812)) = (uint16_t)r3;
    r11 = *(volatile uint32_t *)((_frame + 892));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 24));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r11 + 808)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 28));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 808)) = (uint16_t)r3;
    goto L082e71b0;
    return r0;
}
