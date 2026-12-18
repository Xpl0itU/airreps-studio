/*
 * gap_le_adv_event_proc__08273894 -- S865 stock function at 0x08273894 (ledger extent 384 bytes).
 *
 * C conversion (Task DY, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dy.py with the Task DQ bespoke corpus re-run against this render, 2026-12-15): span 384; standard seeded differential PASS (128 cases); generic directed corpora 148+96 compared, zero failures; bespoke corpus 7 cases zero failures; block coverage 33/35 -- blocks 0x0827394a and 0x08273950 sit behind the a1 == 0x200a gate at 0x08273946, but the entry TBB range gate (index = 0xF3FFDFFA + a1 <= 4) admits only a1 in {0x0C002006..0x0C00200A}, excluding 0x200a, so no input reaches them (Task DQ proof, re-verified fresh this tranche). Promoted at exactly the reachable set under the proven-unreachable precedent (divider block 0x081ca3b2; programme decision (a), RESULTS-DW section 5).
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827117c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271234(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281a7a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283290(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t gap_le_adv_event_proc__08273894(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08273894;
L08273894:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r0;
    r0 = sh_lsl(r2, 0x0000001Bu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = r1;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r2;
    r6 = r3;
    if (!fN) goto L082738ea;
L082738a4:
    r2 = (r2 & ~0x00000010u);
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r2;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082738ac:
    r3 = *(volatile uint32_t *)((_frame + 988));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r1 = 0x06048F00u;
    r0 = 0x0830F803u;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r4;
    r3 = r5;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r7 == 0) goto L082738fa;
L082738c0:
    r0 = ext_08283290(r0, r1, r2, r3);
    r2 = 0x060D6EC1u;
    r3 = 0x000000AFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Du;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x03FFFFF1u;
    r0 = 0x24000003u;
    *(volatile uint8_t *)((_frame + 992)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000010u;
L082738de:
    r0 = ext_08272104(r0, r1, r2, r3);
    r4 = r0;
L082738e4:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082738ea:
    if (r3 == 0) goto L082738f6;
L082738ec:
    r0 = r3;
    r0 = ext_08281a7a(r0, r1, r2, r3);
    r4 = r0;
    goto L082738ac;
L082738f6:
    r4 = r3;
    goto L082738ac;
L082738fa:
    if (r4 != 0) goto L0827395c;
L082738fc:
    r3 = 0xF3FFDFFAu;
    r3 = r3 + r5;
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082739f2;
L08273904:
    switch (r3) {
    case 0: goto L0827390e;
    case 1: goto L082739f2;
    case 2: goto L0827399c;
    case 3: goto L082739c2;
    case 4: goto L0827395c;
    default: return r0; }
L0827390e:
    r3 = *(volatile uint32_t *)((_frame + 988));
    r1 = sh_lsl(r3, 0x0000001Au);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0827399a;
L08273914:
    r3 = (r3 & ~0x00000020u);
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r3 = 0x2008u;
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r3;
    r3 = 0x00000020u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 994)) = (uint8_t)r3;
    r3 = 0x14241518u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 292));
L0827392e:
    *(volatile uint32_t *)((_frame + 995)) = (uint32_t)r3;
L08273932:
    r2 = 0x08273895u;
    r1 = *(volatile uint32_t *)((_frame + 988));
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000010u;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082738e4;
L08273942:
    r3 = 0x200Au;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827395c;
L0827394a:
    r1 = *(volatile uint32_t *)((_frame + 988));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827395c;
L08273950:
    r3 = 0x14241518u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 350)) = (uint8_t)r0;
    r0 = ext_0827117c(r0, r1, r2, r3);
L0827395c:
    r3 = *(volatile uint32_t *)((_frame + 988));
    r6 = 0x14241518u;
    r2 = (r4 | r3);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08273974;
L08273966:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08273980;
L0827396a:
    if (r4 == 0) goto L08273980;
L0827396c:
    r3 = 0x200Au;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08273980;
L08273974:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 350)) = (uint8_t)r0;
    r0 = ext_0827117c(r0, r1, r2, r3);
L08273980:
    r2 = 0x0832C477u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 292));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x000000FCu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x10000006u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 292)) = (uint32_t)r2;
    r1 = r4;
    goto L082738de;
L0827399a:
    r5 = 0x0C002008u;
L0827399c:
    r3 = *(volatile uint32_t *)((_frame + 988));
    r2 = sh_lsl(r3, 0x00000019u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082739c0;
L082739a2:
    r3 = (r3 & ~0x00000040u);
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r3 = 0x2009u;
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r3;
    r3 = 0x00000020u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 994)) = (uint8_t)r3;
    r3 = 0x14241518u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 292));
    { uint64_t _s = (uint64_t)(r3) + (0x00000020u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000020u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0827392e;
L082739c0:
    r5 = 0x0C002009u;
L082739c2:
    r0 = *(volatile uint32_t *)((_frame + 988));
    r3 = sh_lsl(r0, 0x00000018u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0827395c;
L082739c8:
    r3 = 0x200Au;
    r0 = (r0 & ~0x00000080u);
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 994)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Cu;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 995)) = (uint32_t)r3;
    if (!fZ) goto L08273932;
L082739e6:
    r3 = 0x14241518u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 350)) = (uint8_t)r0;
    r0 = ext_08271234(r0, r1, r2, r3);
    goto L08273932;
L082739f2:
    if (r6 == 0) goto L08273a10;
L082739f4:
    r3 = 0x2006u;
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r3;
    r3 = 0x0000000Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 994)) = (uint8_t)r3;
    r3 = 0x14241518u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    *(volatile uint32_t *)((_frame + 995)) = (uint32_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 39)) = (uint8_t)r2;
    goto L08273932;
L08273a10:
    r4 = 0x03FFFFF1u;
    goto L082738e4;
    return r0;
}
