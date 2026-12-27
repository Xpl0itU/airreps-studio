/*
 * app_fn_08256620 -- S865 stock function at 0x08256620.
 *
 * C conversion (Task HM, 2026-12-27) -- promoted to
 * C-semantic under the no-assembly rule. Acceptance is
 * behavioural equivalence on the emulator differential
 * runner, NOT byte identity.
 * Proof (ae2_probe VMA runner via the wired ae2run
 * daemon, formed-input cases, fresh Task HM run,
 * 2026-12-27): 99 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 5/5 (full).
 * Mechanism: promoted under the Task HM chain (see RESULTS-HM for the item census this record belongs to).
 * Candidate generated locally by tools/gen_band.py
 * (sim backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_08256620__08256620.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255ca0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255d18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255d3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255d94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255e14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255f08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255fd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256030(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256094(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825644c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082564c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082564d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825650c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256570(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082565b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256fe4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082570e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082570ee(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08257118(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08257188(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082571dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08257204(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082578a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825795c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08257bec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08257c64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08257d4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08257d84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309510(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a0c0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08256620(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08256620;
L08256620:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x1423B048u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r5 = r0;
    r4 = r1;
    if (r3 == 0) goto L08256668;
L0825662e:
    r3 = r0;
    r1 = 0x060B2198u;
    r0 = 0x08338F98u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000000Eu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08256668;
L08256640:
    switch (r5) {
    case 0: goto L08256662;
    case 1: goto L0825666c;
    case 2: goto L08256816;
    case 3: goto L082566a6;
    case 4: goto L08256748;
    case 5: goto L0825676e;
    case 6: goto L08256776;
    case 7: goto L08256794;
    case 8: goto L0825682e;
    case 9: goto L08256836;
    case 10: goto L0825683e;
    case 11: goto L082567f0;
    case 12: goto L08256846;
    case 13: goto L082568b0;
    case 14: goto L08256986;
    default: return r0; }
L08256662:
    r0 = r4;
    r0 = ext_082564c4(r0, r1, r2, r3);
L08256668:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0825666c:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    if (r4 != 0) goto L0825667c;
L0825666e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = 0x060B21CEu;
    r2 = 0x00000220u;
    r0 = r1 + 0x00000053u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0825667c:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r0 = ext_082571dc(r0, r1, r2, r3);
    if (r0 != 0) goto L0825668c;
L08256684:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = r4;
    r0 = ext_08309e90(r0, r1, r2, r3);
    goto L08256668;
L0825668c:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08256684;
L08256694:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 6)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint32_t)r3;
    goto L08256684;
L082566a6:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_08257204(r0, r1, r2, r3);
    r5 = r0;
    if (r4 != 0) goto L082566bc;
L082566ae:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = 0x060B2223u;
    r2 = 0x0252u;
    r0 = r1 + 0x00000053u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L082566bc:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x060B2278u;
    r0 = 0x08338F98u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08256684;
L082566d8:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    if (r6 == 0) goto L082566e6;
L082566dc:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = ext_08257c64(r0, r1, r2, r3);
    goto L08256684;
L082566e6:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFFFu;
    r2 = 0xFFFCu;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08256726;
L082566f4:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = 0x08338F98u;
    r1 = 0x060B22D2u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08256712;
L0825670c:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_082570e8(r0, r1, r2, r3);
    goto L08256684;
L08256712:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = r3;
    r0 = ext_082570ee(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    r2 = r6;
    r1 = r5;
    r0 = r6;
L08256720:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_08256094(r0, r1, r2, r3);
    goto L08256684;
L08256726:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000001Cu;
    r0 = ext_08257188(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08256684;
L08256732:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082571dc(r0, r1, r2, r3);
    r1 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08256684;
L0825673e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    r0 = *(volatile uint8_t *)((_frame + 1004));
    r2 = r5;
    goto L08256720;
L08256748:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_08257204(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08256668;
L08256752:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 6));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 >> 2) & 0x00000001u;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r0 = ext_08257118(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 996));
    r1 = r4;
    r0 = r2;
    r0 = ext_08256094(r0, r1, r2, r3);
    goto L08256668;
L0825676e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = r4;
    r0 = ext_082564d8(r0, r1, r2, r3);
    goto L08256668;
L08256776:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_08257204(r0, r1, r2, r3);
    if (r0 != 0) goto L08256788;
L0825677c:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = r0;
    r1 = 0x060B2314u;
    r0 = 0x08338F98u;
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L08256668;
L08256788:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08255d3c(r0, r1, r2, r3);
    goto L08256668;
L08256794:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_08257204(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_08221b84(r0, r1, r2, r3);
    if (r4 != 0) goto L082567a6;
L082567a0:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_082578a8(r0, r1, r2, r3);
    goto L08256668;
L082567a6:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r5 = (r3 & 0x00000020u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082567be;
L082567ae:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r5 = (r3 & 0x00000004u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082567b8;
L082567b4:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082567f6;
L082567b8:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r5 = r5 ? (uint32_t)__builtin_clz(r5) : 32u;
    r5 = sh_lsr(r5, 0x00000005u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
L082567be:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r1 = 0x060B235Du;
    r0 = 0x08338F98u;
    r3 = r5;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r5 == 0) goto L082567da;
L082567d4:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082567fa;
L082567da:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08255d3c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08256fe4(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08255d18(r0, r1, r2, r3);
L082567f0:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_0825644c(r0, r1, r2, r3);
    goto L08256668;
L082567f6:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082567be;
L082567fa:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08255d18(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r5 = sh_lsl(r3, 0x0000001Du);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0825680c;
L08256806:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = 0x00000032u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309510(r0, r1, r2, r3);
L0825680c:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08255f08(r0, r1, r2, r3);
    goto L08256668;
L08256816:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    if (r4 != 0) goto L08256826;
L08256818:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = 0x060B23B1u;
    r2 = 0x023Du;
    r0 = r1 + 0x00000053u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08256826:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = r4;
    r0 = ext_08257bec(r0, r1, r2, r3);
    goto L08256684;
L0825682e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = r4;
    r0 = ext_0825650c(r0, r1, r2, r3);
    goto L08256668;
L08256836:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = r4;
    r0 = ext_08256570(r0, r1, r2, r3);
    goto L08256668;
L0825683e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = r4;
    r0 = ext_082565b8(r0, r1, r2, r3);
    goto L08256668;
L08256846:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_08257204(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_08257d4c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08256668;
L08256856:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x060B2406u;
    r0 = 0x08338F98u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0825688e;
L0825686e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_0825795c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000007u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825687e;
L08256876:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08256878:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_08255d18(r0, r1, r2, r3);
    goto L08256668;
L0825687e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r1) + (r0) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r4;
    r0 = ext_08255e14(r0, r1, r2, r3);
    goto L08256668;
L0825688e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08256668;
L08256896:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_0825795c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000007u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08256876;
L0825689e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    { int64_t _d = (int64_t)(r2) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000005u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(0x00000000u) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r1)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r2) + (r1) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = ext_08256030(r0, r1, r2, r3);
    goto L08256668;
L082568b0:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_08257204(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L082568e8;
L082568b8:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08256878;
L082568e8:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x060B245Au;
    r0 = 0x08338F98u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08256966;
L08256900:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08255d3c(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r1 = 0x060B24AEu;
    r0 = 0x08338F98u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r3 = sh_lsl(r1, 0x0000001Cu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08256934;
L0825691c:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08256fe4(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08255d18(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000000Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2;
    r0 = ext_08255ca0(r0, r1, r2, r3);
    goto L08256668;
L08256934:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = (r1 & 0x00000020u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825695e;
L0825693a:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000001Cu;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a0c0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r1 = *(volatile uint32_t *)((_frame + 1004));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    }
    if (fZ) {
        r2 = 0x000003E8u;
    }
    if (!fZ) {
        r1 = r1 + 0x00092000u;
    }
    if (fZ) {
        r1 = r2 * r3 + r1;
    }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = r1 + 0x000007C0u;
    }
L0825695e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = r4;
    r0 = ext_08255d94(r0, r1, r2, r3);
    goto L08256668;
L08256966:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08256668;
L0825696e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08255d3c(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x00000018u;
    r0 = r2;
    r0 = ext_08255fd8(r0, r1, r2, r3);
    goto L08256668;
L08256986:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_08257d84(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08256668;
L08256992:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08256878;
    return r0;
}
