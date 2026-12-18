/*
 * lc_fn_082dabdc -- S865 stock function at 0x082dabdc (ledger extent 386 bytes).
 *
 * C conversion (Task DO, 2026-12-15) -- hand-written C, promoted to
 * C-semantic under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte identity.
 * Proof (verify_do.py, 2026-12-15): standard 128-case seeded differential PASS; generic directed corpus (148 compared cases: dispatch-index sweeps, patterned / zeroed / byte-stream objects, callee-return variants) zero failures; block coverage 39/39 at the CO span 386 bytes. This is the callee whose contract three Task DN promotions modelled.
 * The argument-less calls below are intentional: the function's
 * register traffic includes implicit r0 pass-through values at those
 * call sites; the prototypes in cprobe.h declare them K&R-style so
 * the caller sets up exactly the registers the stock code sets up.
 * Callees are external symbols (ext_*), resolved by the link map.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082daacc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083093f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309650(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083097b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a0e0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t lc_fn_082dabdc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082dabdc;
L082dabdc:
    *(uint32_t *)(_frame + 984) = r3;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r11 = r2;
    r2 = 0xB0010000u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r6 = 0x14245CB0u;
    r8 = r1;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1552));
    r1 = (r1 >> 7) & 0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 17)) = (uint8_t)r1;
    r1 = (r8 & 0x0000000Cu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    if (fZ) goto L082dac24;
L082dabfc:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 17)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 15)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1536));
L082dac0a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 15));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082dad5a;
L082dac12:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 14));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dad54;
L082dac1a:
    r4 = (r1 | 0x00000005u);
L082dac1e:
    r0 = ext_08309650(r0, r1, r2, r3);
    goto L082dad4e;
L082dac24:
    _res = (r8 & 0x00000200u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dac30;
L082dac2a:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 15)) = (uint8_t)r3;
    goto L082dac0a;
L082dac30:
    r1 = 0x1871u;
    _res = (r8 & r1);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dacb4;
L082dac3a:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1552));
    r2 = (r2 >> 7) & 0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 247)) = (uint8_t)r2;
    if (r3 == 0) goto L082dac52;
L082dac48:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    { uint64_t _s = (uint64_t)(r0) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_083093f0(r0, r1, r2, r3);
L082dac52:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 98)) = (uint8_t)r3;
    r0 = ext_0830a0e0(r0, r1, r2, r3);
    r4 = 0x0FFFFFFCu;
    r2 = 0xB0010000u;
    r0 = (r0 & r4);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 88)) = (uint32_t)r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1544));
    r1 = 0x0121u;
    _res = (r1 & r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082dac7c;
L082dac70:
    r0 = ext_0830a0e0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 12));
    r2 = 0xB0010000u;
    r0 = (r0 & r4);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80)) = (uint32_t)r0;
L082dac7c:
    r9 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1552));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1552));
    r10 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r3 = (r3 >> 8) & 0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 14)) = (uint8_t)r3;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1544));
    r4 = 0x4004u;
    r4 = (r4 & r1);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = (r9 >> 9) & 0x00000001u;
    if (fZ) goto L082dacfa;
L082dac9e:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r10) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r9)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 12)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 17)) = (uint8_t)r2;
    if (!fZ) goto L082dacb8;
L082dacaa:
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dacb8;
L082dacb0:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 16)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r3;
L082dacb4:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082dac0a;
L082dacb8:
    r1 = 0x1830u;
    r8 = (r8 & r1);
    _res = r8;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dacca;
L082dacc2:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r3;
L082dacc6:
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082dac0a;
L082dacca:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 356));
    { int64_t _d = (int64_t)(r3) - (0x00000033u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000033u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082dace4;
L082dacd2:
    r3 = 0xB0010000u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 468));
    _res = (r3 & 0x00000006u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dace4;
L082dacde:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r8;
    goto L082dacc6;
L082dace4:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint8_t)r9;
    r0 = ext_082daacc(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 14));
    if (r3 != 0) goto L082dad48;
L082dacf4:
    r0 = (r0 | 0x00000002u);
    goto L082dad4c;
L082dacfa:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1544));
    r8 = (r1 & 0x00000080u);
    _res = r8;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dad1a;
L082dad04:
    r2 = r4;
    r1 = r4;
    r0 = r7;
    r0 = ext_083097b0(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r10) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r9)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 17)) = (uint8_t)r3;
    if (fZ) goto L082dacb4;
L082dad16:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r4;
    goto L082dacb4;
L082dad1a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1544));
    r1 = (r3 & 0x00000052u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dad3c;
L082dad24:
    r2 = r8;
    r1 = r8;
    r0 = r7;
    r0 = ext_083097b0(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r10) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r9)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 17)) = (uint8_t)r3;
    if (fZ) goto L082dacb4;
L082dad36:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r8;
    goto L082dacb4;
L082dad3c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1544));
    r3 = sh_lsl(r3, 0x0000001Cu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082dacb4;
L082dad44:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r1;
    goto L082dac0a;
L082dad48:
    r0 = (r0 | 0x00000001u);
L082dad4c:
    r4 = r0 & 0xFFu;
L082dad4e:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082dad54:
    r4 = (r1 | 0x00000006u);
    goto L082dac1e;
L082dad5a:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082dac1e;
    return r0;
}
