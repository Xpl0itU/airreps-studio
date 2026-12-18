/*
 * app_fn_0828cd14 -- S865 stock function at 0x0828cd14 (ledger extent 584 bytes).
 *
 * C conversion (Task DR, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dr.py, 2026-12-15): span 676; standard 128-case seeded differential PASS; generic directed corpora 148/96 compared, zero failures; bespoke corpus (11 cases: ledger extent 584 truncates this TBH dispatcher (case target 0x0828cf74 lies outside); adjudicated at the true span 676 under the programme extent rule. TBH on a0-1, 7 cases: case 1 via ext_08285efc/ext_0828cc18 (compare constant 0x03fffff2), case 3 via the ext_083064a6 call sequence, case 4 via ext_0828cc18 == 0x03fffff2) zero failures; block coverage 52/52.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281bd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281c04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082828f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828298c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283d60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285900(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285ea8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285efc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828ca18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828cc18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083064a6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306788(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_0828cd14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828cd14;
L0828cd14:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r3;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r3 = r0;
    r6 = r1;
    r0 = 0x0832DCA7u;
    r1 = 0x0602E962u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000006u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0828cf58;
L0828cd30:
    switch (r4) {
    case 0: goto L0828cd42;
    case 1: goto L0828cd68;
    case 2: goto L0828cdf4;
    case 3: goto L0828ce2e;
    case 4: goto L0828cee4;
    case 5: goto L0828cf42;
    case 6: goto L0828cf74;
    default: return r0; }
L0828cd42:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r4;
    if (r4 == 0) goto L0828cd6c;
L0828cd48:
    r3 = 0x0828D02Du;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_08285ea8(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r0 = 0x54000001u;
    r3 = (r3 | 0x00000004u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828cd62:
    r0 = ext_081fd558(r0, r1, r2, r3);
    goto L0828cd6c;
L0828cd68:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    if (r7 != 0) goto L0828cd70;
L0828cd6c:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828cdec;
L0828cd70:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 48));
    r3 = (r4 & ~0x00000004u);
    r3 = (r3 | 0x00000008u);
    r4 = (r4 & 0x00000010u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 48)) = (uint32_t)r3;
    if (fZ) goto L0828cda8;
L0828cd82:
    r0 = r7;
    r0 = ext_08285efc(r0, r1, r2, r3);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 48));
    r4 = r0;
    if (r0 == 0) goto L0828cddc;
L0828cd8e:
    r5 = (r5 & ~0x00000010u);
    r1 = 0x08310EF9u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 48)) = (uint32_t)r5;
    r0 = r7;
    r0 = ext_0828cc18(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0828cdb4;
L0828cda0:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 48));
    r3 = (r3 | 0x00000030u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 48)) = (uint32_t)r3;
L0828cda8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
L0828cdac:
    r0 = 0x54000002u;
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828ce1c;
L0828cdb4:
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828cda8;
L0828cdba:
    r1 = 0x0602E91Cu;
    r0 = 0x0832DCA7u;
    r3 = r7;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 36)) = (uint8_t)r3;
    r3 = 0x00000020u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 40)) = (uint32_t)r3;
    r0 = r7 + 0x0000001Cu;
    r0 = ext_08281bd8(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828cda8;
L0828cddc:
    r5 = (r5 & ~0x00000008u);
    r2 = r0;
    r1 = 0x0602E8F1u;
    r0 = 0x0832DCA7u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 48)) = (uint32_t)r5;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
L0828cdec:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828cdf4:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = r5;
    r0 = ext_08285ea8(r0, r1, r2, r3);
    r1 = 0x0828D339u;
    r0 = ext_08283d60(r0, r1, r2, r3);
    r3 = r0;
    if (r0 == 0) goto L0828ce22;
L0828ce06:
    r1 = 0x0602E8AAu;
    r0 = 0x0832DCA7u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
L0828ce10:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x54000003u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48)) = (uint32_t)r4;
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r5;
    r1 = r4;
L0828ce1c:
    r0 = ext_081fd558(r0, r1, r2, r3);
    goto L0828cdec;
L0828ce22:
    r2 = r0;
    r1 = 0x0602E86Eu;
    r0 = 0x0832DCA7u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    goto L0828ce10;
L0828ce2e:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x0602E82Fu;
    r0 = 0x0832DCA7u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r8;
    r3 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828cd6c;
L0828ce48:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828cd6c;
L0828ce4e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r1 = 0x0832DCAFu;
    r5 = r5 + r3;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r6 = r0;
    if (r0 == 0) goto L0828ce7a;
L0828ce5e:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    { uint64_t _s = (uint64_t)(r0) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 992)) = r8;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r4;
    r0 = ext_08306788(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    *(volatile uint8_t *)((_frame + 996)) = (uint8_t)r0;
    r1 = r4;
    r0 = 0x54000008u;
    goto L0828ce1c;
L0828ce7a:
    r1 = 0x0832DCB7u;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0828cea0;
L0828ce86:
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    { uint64_t _s = (uint64_t)(r0) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 992)) = r8;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r6;
    r0 = ext_08306788(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    *(volatile uint8_t *)((_frame + 996)) = (uint8_t)r0;
    r1 = r6;
    r0 = 0x54000007u;
    goto L0828cd62;
L0828cea0:
    r1 = 0x08311F05u;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    if (r0 == 0) goto L0828ceb4;
L0828ceaa:
    r1 = r4;
    r0 = r8;
    r0 = ext_0828ca18(r0, r1, r2, r3);
    goto L0828cdec;
L0828ceb4:
    r1 = 0x0830E857u;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0828ceca;
L0828cec0:
    r1 = 0x03FFFFF1u;
    r0 = r8;
    r0 = ext_0828ca18(r0, r1, r2, r3);
    goto L0828cd6c;
L0828ceca:
    r1 = 0x0832D556u;
    r0 = r5;
    r0 = ext_083064a6(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828cd6c;
L0828ced8:
    r0 = 0x54000006u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r8;
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r1 = r4;
    goto L0828ce1c;
L0828cee4:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    r6 = (r2 & 0x00000008u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828cd6c;
L0828cef0:
    r2 = (r2 | 0x00000008u);
    r1 = 0x08310EF9u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48)) = (uint32_t)r2;
    r0 = r5;
    r0 = ext_0828cc18(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0828cf1a;
L0828cf02:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    r2 = (r2 | 0x00000008u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48)) = (uint32_t)r2;
    r1 = r0;
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r0 = 0x54000002u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r5;
    r0 = ext_081fd558(r0, r1, r2, r3);
L0828cf16:
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r5;
    goto L0828cdac;
L0828cf1a:
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828cf16;
L0828cf20:
    r1 = 0x0602E7E9u;
    r0 = 0x0832DCA7u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 36)) = (uint8_t)r3;
    r3 = 0x00000020u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 40)) = (uint32_t)r3;
    r0 = r5 + 0x0000001Cu;
    r0 = ext_08281bd8(r0, r1, r2, r3);
    r4 = r6;
    goto L0828cf16;
L0828cf42:
    r1 = 0x0828CD15u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_08285900(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0828cf5c;
L0828cf4e:
    r1 = 0x0602E7A8u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828cf52:
    r0 = 0x0832DCA7u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
L0828cf58:
    r4 = 0x03FFFFF1u;
    goto L0828cdec;
L0828cf5c:
    r2 = 0x0000016Cu;
    r1 = 0x0832DCD5u;
    r0 = 0x0000000Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082828f4(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L0828cf70;
L0828cf6c:
    r1 = 0x0602E769u;
    goto L0828cf52;
L0828cf70:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r0;
    goto L0828cdec;
L0828cf74:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r3 = sh_lsl(r3, 0x0000001Cu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0828cf88;
L0828cf7c:
    r0 = 0x54000003u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r4;
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd558(r0, r1, r2, r3);
L0828cf88:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    if (r3 == 0) goto L0828cfa6;
L0828cf8e:
    r1 = 0x0602E72Eu;
    r0 = 0x0832DCA7u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = r4 + 0x0000001Cu;
    r0 = ext_08281c04(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint8_t)r3;
L0828cfa6:
    r2 = 0x0832DCD5u;
    r3 = 0x00000186u;
    r1 = r4;
    r0 = 0x0000000Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828298c(r0, r1, r2, r3);
    goto L0828cd6c;
    return r0;
}
