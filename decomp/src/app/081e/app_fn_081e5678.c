/*
 * app_fn_081e5678 -- S865 stock function at 0x081E5678.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 6/6 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081e5678__081e5678.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0ee6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d0eea(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dd92c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ddb54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ddb8c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e5560(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308db0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_081e5678(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e5678;
L081e5678:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 1012)) = (uint16_t)r3;
    r0 = ext_081d0ee6(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_081d0eea(r0, r1, r2, r3);
    r3 = 0x0830E8B8u;
    r1 = 0x0830E882u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r0 << 2)));
    *(volatile uint32_t *)((_frame + 996)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 996)) + 4) = r3;
    r3 = 0x0830E5DDu;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r0 = 0x08339318u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0181u;
    r0 = ext_08308db0(r0, r1, r2, r3);
    r3 = sh_lsl(r4, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081e5770;
L081e56ac:
    r0 = ext_081dd92c(r0, r1, r2, r3);
    r3 = 0x0830E990u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r0 << 2)));
    *(volatile uint32_t *)((_frame + 996)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 996)) + 4) = r3;
    r3 = 0x0830E5FCu;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x0000018Eu;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081e56c4:
    r1 = 0x0830E882u;
    r0 = 0x08339318u;
    r0 = ext_08308db0(r0, r1, r2, r3);
    r3 = 0x04024404u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r2 = (r2 & 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e56de;
L081e56d6:
    r1 = 0x0601A8B5u;
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
L081e56de:
    r3 = 0xE0101000u;
    r1 = 0x0601A8F1u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = 0x08339318u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0xE0101004u;
    r1 = 0x0601A919u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = 0x08339318u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0xA2240214u;
    r1 = 0x0601A941u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = 0x08339318u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_081e5560(r0, r1, r2, r3);
    r3 = 0x14206EB0u;
    r1 = 0x0830E882u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r0;
    r3 = 0x0830E894u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r0 << 2)));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r3 = 0x0830E63Au;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r0 = 0x08339318u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x01B1u;
    r0 = ext_08308db0(r0, r1, r2, r3);
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000014u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081ddb8c(r0, r1, r2, r3);
    r2 = r4;
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000013u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 1011)) = (uint8_t)r4;
    r0 = ext_081ddb54(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4;
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000013u;
    r0 = r4;
    *(volatile uint8_t *)((_frame + 1011)) = (uint8_t)r3;
    r0 = ext_081ddb54(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 1012));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r1 = 0x0601A969u;
    r3 = *(volatile uint8_t *)((_frame + 1013));
    r0 = 0x08339318u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L081e5770:
    r3 = 0x0830E924u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r4 << 2)));
    *(volatile uint32_t *)((_frame + 996)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 996)) + 4) = r3;
    r3 = 0x0830E61Cu;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x0191u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081e56c4;
    return r0;
}
