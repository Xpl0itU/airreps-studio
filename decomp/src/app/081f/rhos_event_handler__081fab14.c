/* S865 C-conversion proof (Task FA2, 2026-12-18): C-semantic promotion.
 * Ladder: std PASS, gen 148 compared zero failures, gen2 96
 * compared zero failures, bespoke 29 compared (all HAND in
 * verify_ej.py _cases_081fab14) zero failures; block coverage
 * 69/69.
 * The function is a command handler on the word in r0
 * (offsets 1/2/6/7/8/9 above 0x50000000 reach the TBH
 * dispatch, everything else returns 0x03fffff1) against the
 * RAM context at 0x142318b0 and the request struct in r2.
 * The HAND builder pokes the context fields in place, forms
 * the request in scratch, and models only the callees whose
 * returns steer: 0x081faff0 against 0x08265430 (the
 * allocation bound check), 0x081fa204 (buffer fetch, zero vs
 * nonzero), 0x08295df8 (0 / 0x03fffffa / other) and
 * 0x08295e70; every other callee is a pass-through stub whose
 * return is unused.
 *
 * Task NR addendum (2026-12-29): the proof above covers the
 * stock-faithful source as converted by Task FA2. The id-9
 * case in this file now additionally carries the maintainer-
 * approved deliberate divergence recorded in
 * INVESTIGATION-T1 §10 (role-adoption fix: no finalisation
 * while no AWS link exists), gated separately under Task
 * NR; the proof above is NOT restated for the modified
 * source.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa0c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa1a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa204(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa298(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa2c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa320(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa404(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa448(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081faa8c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081faff0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb03c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb0e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb0ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fca18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08265430(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295df8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295e70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t rhos_event_handler__081fab14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fab14;
L081fab14:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r2;
    r2 = r0 + 0xB0000000u;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
    r6 = r1;
    r4 = r0 + 0xB0000000u;
    if ((!fC || fZ)) goto L081fab34;
L081fab2c:
    { int64_t _d = (int64_t)(r4) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000006u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081fadb0;
L081fab34:
    r5 = 0x142318B0u;
    r1 = 0x06027697u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    r0 = 0x08338D4Cu;
    *(volatile uint32_t *)((_frame + 976)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r2;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r2 = sh_lsl(r3, 0x0000001Du);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081fab64;
L081fab4c:
    r0 = 0x08338D4Cu;
    r1 = 0x060276E6u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x00000004u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint32_t)r3;
    r0 = ext_081fa448(r0, r1, r2, r3);
L081fab64:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r4) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000008u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081fab86;
L081fab6a:
    switch (r4) {
    case 0: goto L081fab80;
    case 1: goto L081fab98;
    case 2: goto L081fab86;
    case 3: goto L081fab86;
    case 4: goto L081fab86;
    case 5: goto L081fabea;
    case 6: goto L081fac92;
    case 7: goto L081fad34;
    case 8: goto L081fad48;
    default: return r0; }
L081fab80:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r4 = (r4 | r6);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fab8a;
L081fab86:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081fab92;
L081fab8a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r1 = r4;
    r0 = ext_081fa2c4(r0, r1, r2, r3);
L081fab92:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L081fab98:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fabb2;
L081fab9e:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fabb2;
L081faba6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fabd6;
L081fabae:
    r0 = ext_081fa404(r0, r1, r2, r3);
L081fabb2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fabdc;
L081fabba:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x06027735u;
    r0 = 0x08338D4Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = 0x142318B0u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint32_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint8_t)r4;
    r0 = ext_082665c0(r0, r1, r2, r3);
    goto L081fab92;
L081fabd6:
    r0 = ext_081fa1a8(r0, r1, r2, r3);
    goto L081fabb2;
L081fabdc:
    r1 = 0x06027777u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081fabe2:
    r0 = 0x08338D4Cu;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081fab86;
L081fabea:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fac38;
L081fabf4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint8_t)r1;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fac52;
L081fabfe:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fac5e;
L081fac04:
    { int64_t _d = (int64_t)(r2) - (0x00000060u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000060u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fac68;
L081fac08:
    if (r1 != 0) goto L081fac68;
L081fac0a:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fac8a;
L081fac0e:
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fac7e;
L081fac12:
    r0 = 0x142318B0u;
    r0 = ext_081fb0e8(r0, r1, r2, r3);
L081fac18:
    r0 = ext_081fa298(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000014u;
    r0 = ext_081fc7c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r0 = *(volatile uint32_t *)((_frame + 996));
    r3 = (r3 | 0x00000004u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint32_t)r3;
    r0 = ext_081fc7c4(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fca18(r0, r1, r2, r3);
    goto L081fab86;
L081fac38:
    { int64_t _d = (int64_t)(r1) - (0x00000060u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000060u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fac4a;
L081fac3c:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    { int64_t _d = (int64_t)(r0) - (0x00000060u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000060u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fac4a;
L081fac42:
    r0 = r3;
    r0 = ext_081fa2c4(r0, r1, r2, r3);
    goto L081fab86;
L081fac4a:
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r1 = 0x060277C8u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081fabe2;
L081fac52:
    r1 = 0x0602781Bu;
    r0 = 0x08338D4Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081fab86;
L081fac5e:
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fac68;
L081fac62:
    if (r2 != 0) goto L081fac68;
L081fac64:
    { int64_t _d = (int64_t)(r1) - (0x00000060u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000060u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fac0a;
L081fac68:
    *(volatile uint32_t *)((_frame + 976)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r1;
    r0 = 0x08338D4Cu;
    r1 = 0x0602785Eu;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fab86;
L081fac7a:
    r0 = r6;
    goto L081facc6;
L081fac7e:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    r0 = 0x142318B0u;
    r0 = ext_081fb0ec(r0, r1, r2, r3);
    goto L081fac18;
L081fac8a:
    r0 = r6;
    r0 = ext_081fa448(r0, r1, r2, r3);
    goto L081fab86;
L081fac92:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    if (r4 != 0) goto L081faca2;
L081fac96:
    r1 = 0x060278D0u;
    r0 = 0x08338D4Cu;
    r2 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081fab92;
L081faca2:
    if (r6 != 0) goto L081facf2;
L081faca4:
    r1 = 0x142318E6u;
    r0 = r1 - 0x00000036u;
    r0 = ext_081faff0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r0;
    r0 = ext_08265430(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 988));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081faccc;
L081facba:
    r0 = 0x08338D4Cu;
    r1 = 0x06027912u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x03FFFFF5u;
L081facc6:
    r0 = ext_081fa404(r0, r1, r2, r3);
    goto L081fab86;
L081faccc:
    r0 = r3;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r0 = ext_081fa204(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 988));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48)) = (uint32_t)r0;
    r1 = r0;
    if (r0 == 0) goto L081fad1e;
L081facdc:
    r2 = 0x142318E6u;
    r0 = r2 - 0x00000036u;
    r0 = ext_081fb03c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    r2 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r0 = ext_08295df8(r0, r1, r2, r3);
    r6 = r0;
L081facf2:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    if (r0 == 0) goto L081facfe;
L081facf6:
    r0 = ext_081fa184(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48)) = (uint32_t)r3;
L081facfe:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fab86;
L081fad04:
    r3 = 0x03FFFFFAu;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fac7a;
L081fad0a:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 44));
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 44)) = (uint32_t)r3;
    if (r4 == 0) goto L081fad2c;
L081fad12:
    r1 = 0x142318D8u;
    r0 = 0x0830F632u;
    r2 = 0x00000064u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081fad18:
    r0 = ext_081fa320(r0, r1, r2, r3);
    goto L081fab86;
L081fad1e:
    r0 = 0x08338D4Cu;
    r1 = 0x06027958u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x03FFFFF2u;
    goto L081facc6;
L081fad2c:
    r0 = r6;
    r0 = ext_081fa404(r0, r1, r2, r3);
    goto L081fab92;
L081fad34:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fab86;
L081fad3a:
    r3 = 0x03FFFFFAu;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fac7a;
L081fad40:
    r1 = 0x142318D8u;
    r0 = 0x0830F61Au;
    r2 = 0x00000064u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081fad18;
L081fad48:
    r0 = ext_081fdb00(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6)) = (uint8_t)r0;
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fab86;
L081fad54:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r0 = ext_08295e70(r0, r1, r2, r3);
    r1 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fab86;
L081fad62:
    /* Task NR (2026-12-29): deliberate divergence, maintainer-
       approved 2026-12-29 21:51 — defer finalisation while no
       AWS link exists. The AWS link byte (0x1424193C + 8) reads
       0x40 only after the partner-fed sync sequence has run
       (INVESTIGATION-T1 §§7-8); when the byte adopted into
       [ctx+6] above is 0x40 but the link byte is not, the
       adoption came from the local mirror with no partner
       behind it: skip this case's finalising effects ([ctx+7]
       set, OS post, subscriber fan-out, message-field
       processing) and return 0, as this case's other early
       exits do. See INVESTIGATION-T1 §10. */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    if (r3 == 0x40u) {
        r3 = *(volatile uint8_t *)(uintptr_t)0x14241944u;
        if (r3 != 0x40u) goto L081fab86;
    }
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x142318B0u;
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7)) = (uint8_t)r4;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = r6;
    r0 = r6;
    r0 = ext_081fa0c8(r0, r1, r2, r3);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 40));
    if (r6 == 0) goto L081fad96;
L081fad7a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 36));
    if (r3 == 0) goto L081fad96;
L081fad7e:
    r0 = r3;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r0 = ext_081fa204(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 988));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48)) = (uint32_t)r0;
    if (r0 == 0) goto L081fad9e;
L081fad8c:
    r2 = r3;
    r1 = r6;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52)) = (uint16_t)r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
L081fad96:
    { uint64_t _s = (uint64_t)(r7) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_081faa8c(r0, r1, r2, r3);
    goto L081fab86;
L081fad9e:
    r1 = 0x0602799Fu;
    r0 = 0x08338D4Cu;
    r2 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x03FFFFF2u;
    r0 = ext_081fa1a8(r0, r1, r2, r3);
    goto L081fad96;
L081fadb0:
    r4 = 0x03FFFFF1u;
    goto L081fab92;
    return r0;
}
