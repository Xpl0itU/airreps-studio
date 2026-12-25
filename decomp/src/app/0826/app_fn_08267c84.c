/*
 * app_fn_08267c84 -- S865 stock function at 0x08267C84.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 26/26 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08267c84__08267c84.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826774c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826b74c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306348(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08267c84(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08267c84;
L08267c84:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = 0x0832A09Eu;
    r0 = ext_0826774c(r0, r1, r2, r3);
    r10 = (r4 & 0x00000020u);
    _res = r10;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08267c9e;
L08267c98:
    r0 = 0x0832A0B8u;
    r0 = ext_0826774c(r0, r1, r2, r3);
L08267c9e:
    r9 = (r4 & 0x00000010u);
    _res = r9;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08267caa;
L08267ca4:
    r0 = 0x0832A0F7u;
    r0 = ext_0826774c(r0, r1, r2, r3);
L08267caa:
    r8 = (r4 & 0x00000008u);
    _res = r8;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08267cb6;
L08267cb0:
    r0 = 0x0832A12Fu;
    r0 = ext_0826774c(r0, r1, r2, r3);
L08267cb6:
    r7 = (r4 & 0x00000002u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08267cc6;
L08267cbc:
    r3 = 0xE000ED00u;
    r0 = 0x0832A168u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 52));
    r0 = ext_0826774c(r0, r1, r2, r3);
L08267cc6:
    r6 = (r4 & 0x00000001u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08267cd2;
L08267ccc:
    r0 = 0x0832A188u;
    r0 = ext_0826774c(r0, r1, r2, r3);
L08267cd2:
    r4 = (r4 & 0x00000080u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08267ce2;
L08267cd8:
    r3 = 0xE000ED00u;
    r0 = 0x0832A1C8u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 52));
    r0 = ext_0826774c(r0, r1, r2, r3);
L08267ce2:
    r3 = 0x04024404u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = sh_lsl(r3, 0x0000001Cu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08267da6;
L08267cea:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000007Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 864) + 0x00000004u;
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r5;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = 0x0832A09Eu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832A09Eu;
    r1 = 0x142412ACu;
    r3 = r0;
    r0 = r5;
    r0 = ext_0826b74c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08267d22;
L08267d10:
    r0 = 0x0832A0B8u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832A0B8u;
    r1 = 0x142412ACu;
    r3 = r0;
    r0 = r5;
    r0 = ext_0826b74c(r0, r1, r2, r3);
L08267d22:
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08267d3a;
L08267d28:
    r0 = 0x0832A0F7u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832A0F7u;
    r1 = 0x142412ACu;
    r3 = r0;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
L08267d3a:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08267d52;
L08267d40:
    r0 = 0x0832A12Fu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832A12Fu;
    r1 = 0x142412ACu;
    r3 = r0;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
L08267d52:
    if (r7 == 0) goto L08267d72;
L08267d54:
    r3 = 0xE000ED00u;
    r1 = 0x0832A168u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 52));
    r0 = (uint32_t)(uintptr_t)(_frame + 864);
    r0 = ext_08306348(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 864);
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0;
    r2 = (uint32_t)(uintptr_t)(_frame + 864);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
L08267d72:
    if (r6 == 0) goto L08267d86;
L08267d74:
    r0 = 0x0832A188u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = 0x0832A188u;
    r1 = 0x142412ACu;
    r3 = r0;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
L08267d86:
    if (r4 == 0) goto L08267da6;
L08267d88:
    r3 = 0xE000ED00u;
    r1 = 0x0832A1C8u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 52));
    r0 = (uint32_t)(uintptr_t)(_frame + 864);
    r0 = ext_08306348(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 864);
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x142412ACu;
    r3 = r0;
    r2 = (uint32_t)(uintptr_t)(_frame + 864);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826b74c(r0, r1, r2, r3);
L08267da6:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
