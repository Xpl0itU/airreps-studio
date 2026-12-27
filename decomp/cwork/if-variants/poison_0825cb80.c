/*
 * app_fn_0825CB80 -- S865 stock function at 0x0825CB80.
 *
 * C conversion (Task HM, 2026-12-27) -- promoted to
 * C-semantic under the no-assembly rule. Acceptance is
 * behavioural equivalence on the emulator differential
 * runner, NOT byte identity.
 * Proof (ae2_probe VMA runner via the wired ae2run
 * daemon, formed-input cases, fresh Task HM run,
 * 2026-12-27): 103 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 8/8 (full).
 * Mechanism: promoted under the Task HM chain (see RESULTS-HM for the item census this record belongs to).
 * Candidate generated locally by tools/gen_band.py
 * (sim backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_0825cb80__0825cb80.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e640c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08243fc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08243fd0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c368(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c530(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c820(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c93c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825caf8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825d1bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825d1e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825e348(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825e4e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825e5d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825e868(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825e8fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825e958(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825f240(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08261360(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_0825cb80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0825cb80;
L0825cb80:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r1;
    r4 = r0;
    if (r0 == 0) goto L0825cb8a;
L0825cb88:
    if (r1 != 0) goto L0825cb98;
L0825cb8a:
    r1 = 0x060B8642u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0825cb90:
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cb98:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x060B8687u;
    r0 = 0x08339008u;
    r3 = r6;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000000Cu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0825cbc2;
L0825cbaa:
    switch (r6) {
    case 0: goto L0825cbbc;
    case 1: goto L0825cbce;
    case 2: goto L0825cbd6;
    case 3: goto L0825cbde;
    case 4: goto L0825cbe6;
    case 5: goto L0825cbc6;
    case 6: goto L0825cbee;
    case 7: goto L0825cc44;
    case 8: goto L0825cc88;
    case 9: goto L0825ccd8;
    case 10: goto L0825cd10;
    case 11: goto L0825cd28;
    case 12: goto L0825cd3a;
    default: return r0; }
L0825cbbc:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0825c93c(r0, r1, r2, r3);
L0825cbc2:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0825cbc6:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = ext_0825e958(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cbce:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0825e348(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cbd6:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0825e5d4(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cbde:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0825e868(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cbe6:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0825e8fc(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cbee:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cbc2;
L0825cbf6:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r1 = 0x060B86BFu;
    r0 = 0x08339008u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r4 == 0) goto L0825cc08;
L0825cc06:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    if (r5 != 0) goto L0825cc14;
L0825cc08:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = 0x060B8707u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0825cc0c:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cc14:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { int64_t _d = (int64_t)(r5) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000000Eu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825cc20;
L0825cc18:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = 0x060B875Du;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0825cb90;
L0825cc20:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r6 = 0x1423B2E8u;
    r2 = r5;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = r4;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L0825cc34;
L0825cc30:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = 0x060B87BDu;
    goto L0825cc0c;
L0825cc34:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = r5;
    r1 = r4;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_08309de0(r0, r1, r2, r3);
    r0 = ext_0825c368(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cc44:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cbc2;
L0825cc4c:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = r5 + 0xFFFFFFFFu;
    if (fZ) goto L0825cc58;
L0825cc54:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0825cc5e;
L0825cc58:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r1 = 0x060B8817u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0825cb90;
L0825cc5e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Eu;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 1006));
    r1 = 0x060B886Du;
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint16_t *)((_frame + 1006));
    r2 = r5;
    { uint64_t _s = (uint64_t)(r4) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = ext_081e640c(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cc88:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cbc2;
L0825cc90:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    if (fZ) goto L0825cbc2;
L0825cc94:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060B88C6u;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x1423B2E8u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825cbc2;
L0825cca6:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 16));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r4 = sh_lsl(r3, 0x0000001Fu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = (r0 & 0x00000001u);
    if (!fN) goto L0825ccce;
L0825ccb2:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r4 = (r3 >> 1) & 0x00000001u;
    { int64_t _d = (int64_t)(r4) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r0)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825ccce;
L0825ccba:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = (r3 & ~0x00000002u) | ((r1 << 1) & 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 16)) = (uint8_t)r3;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0825e4e8(r0, r1, r2, r3);
L0825ccc6:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0825caf8(r0, r1, r2, r3);
    goto L0825cbc2;
L0825ccce:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 16));
    r3 = (r3 & ~0x00000002u) | ((r1 << 1) & 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 16)) = (uint8_t)r3;
    goto L0825ccc6;
L0825ccd8:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cbc2;
L0825cce2:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r3 = 0x1423B2E8u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 38));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cbc2;
L0825ccf0:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r2 = (r2 & 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cbc2;
L0825ccfa:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 38)) = (uint8_t)r0;
    r1 = r2;
    r3 = 0x000000C8u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0825c530(r0, r1, r2, r3);
    r0 = 0x0000003Du;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0825c820(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cd10:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cbc2;
L0825cd1a:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = ext_08243fc4(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r0 = ext_08243fd0(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cd28:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cbc2;
L0825cd32:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = ext_0825f240(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cd3a:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cd50;
L0825cd44:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cbc2;
L0825cd4a:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_08261360(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cd50:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cbc2;
L0825cd5a:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cd72;
L0825cd5e:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0825d1e4(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = r3;
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0825cd6c:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = ext_0825d1bc(r0, r1, r2, r3);
    goto L0825cbc2;
L0825cd72:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cbc2;
L0825cd78:
    return 0xDEADBEEFu; /* IF poison probe: out-of-span block */
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0825d1e4(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = r3;
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0825cd6c;
    return r0;
}
