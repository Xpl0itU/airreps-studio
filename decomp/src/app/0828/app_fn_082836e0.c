/*
 * app_fn_082836e0 -- S865 stock function at 0x082836E0.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 17/17 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082836e0__082836e0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826d700(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826dbf8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271504(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281b94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282bf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082969e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082972f0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082836e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082836e0;
L082836e0:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = 0x142418C8u;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000004u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r3;
    r0 = ext_081fc7c0(r0, r1, r2, r3);
    r3 = 0x142418C4u;
    r0 = *(volatile uint32_t *)((_frame + 996));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r0 = ext_081fc7c4(r0, r1, r2, r3);
    r6 = sh_lsl(r4, 0x00000019u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08283708;
L08283704:
    r0 = ext_0826d700(r0, r1, r2, r3);
L08283708:
    r5 = sh_lsl(r4, 0x0000001Fu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08283710;
L0828370c:
    r0 = ext_08282bf4(r0, r1, r2, r3);
L08283710:
    r0 = sh_lsl(r4, 0x0000001Eu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0828371c;
L08283714:
    r0 = ext_082972f0(r0, r1, r2, r3);
    r0 = ext_0826dbf8(r0, r1, r2, r3);
L0828371c:
    r1 = sh_lsl(r4, 0x0000001Du);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08283724;
L08283720:
    r0 = ext_0826dbf8(r0, r1, r2, r3);
L08283724:
    r2 = sh_lsl(r4, 0x0000001Bu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08283758;
L08283728:
    r6 = 0x1424142Bu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08283778;
L08283730:
    r0 = ext_082969e8(r0, r1, r2, r3);
    r1 = 0x0604DD9Au;
    r5 = r0;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0832E72Eu;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
L08283742:
    r0 = 0x24000002u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = ext_08272104(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    if (r3 == 0) goto L08283758;
L08283750:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    r0 = ext_08271504(r0, r1, r2, r3);
L08283758:
    r3 = sh_lsl(r4, 0x0000001Au);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08283760;
L0828375c:
    r0 = ext_08281b94(r0, r1, r2, r3);
L08283760:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4;
    r1 = r4;
    r0 = 0x08010001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r4;
    r0 = ext_081fd558(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08283778:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08283742;
    return r0;
}
