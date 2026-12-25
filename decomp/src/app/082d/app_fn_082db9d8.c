/*
 * app_fn_082db9d8 -- S865 stock function at 0x082DB9D8.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 20/20 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082db9d8__082db9d8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082db91c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308be0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308ff0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309d50(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082db9d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082db9d8;
L082db9d8:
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
    r2 = 0x04025B98u;
    r5 = 0x0402445Cu;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 556));
    r3 = 0x14245C59u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 36)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r2;
    if (fZ) goto L082dbaa4;
L082db9f8:
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dbb2e;
L082db9fe:
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082dba9e;
L082dba02:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 52));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 48));
    r7 = 0x14245C9Cu;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r8 = 0x14245CA0u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r1 = 0x060CE680u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r7 = 0xB0010000u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 60)) = (uint8_t)r3;
    r8 = 0x0429770Cu;
    r0 = ext_08309d50(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 388)) = (uint32_t)r8;
    r0 = r6 + 0x00000048u;
    r0 = ext_08308be0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    if (r3 == 0) goto L082dba68;
L082dba4c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 436));
    r3 = (r3 & ~0x0FFF0000u) | ((r2 << 16) & 0x0FFF0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 436)) = (uint32_t)r3;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = ext_08308ff0(r0, r1, r2, r3);
L082dba68:
    r1 = 0x04297350u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 967));
    r2 = sh_lsr(r2, 0x00000004u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 965));
    r1 = 0x060CE6DBu;
    r2 = sh_lsr(r2, 0x00000004u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = 0xB0010000u;
    r3 = 0x000000E3u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 416)) = (uint32_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 420)) = (uint8_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r2;
L082dba9a:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
L082dba9e:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082dbaa4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    if (r3 == 0) goto L082dbaca;
L082dbaaa:
    r3 = 0xB0010000u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 800));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 436));
    r2 = (r2 & ~0x0FFF0000u) | ((r1 << 16) & 0x0FFF0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 436)) = (uint32_t)r2;
    r1 = 0x0429770Cu;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308ff0(r0, r1, r2, r3);
L082dbaca:
    r8 = 0xB0010000u;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 1536));
    r0 = r4;
    r1 = r1 & 0xFFFFu;
    r0 = ext_082db91c(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 1536));
    r2 = sh_lsl(r3, 0x00000019u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r7 = r0;
    if (!fN) goto L082dbaf6;
L082dbae4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 60));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56));
    r1 = 0x060CE72Bu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L082dbaf6:
    r3 = sh_lsl(r7, 0x0000001Au);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082dbb60;
L082dbafa:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    if (r3 == 0) goto L082dbb1c;
L082dbb00:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 415));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    r2 = (r2 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 415));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    r2 = (r2 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint8_t)r2;
L082dbb1c:
    r3 = 0xB0010000u;
    r2 = 0x0000002Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 416)) = (uint32_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r2;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082dba9a;
L082dbb2e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 412));
    if (r2 == 0) goto L082dbb50;
L082dbb34:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 416));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 9));
    r1 = (r1 & ~0x000000F0u) | ((r0 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 9)) = (uint8_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 416));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 11));
    r1 = (r1 & ~0x000000F0u) | ((r0 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 11)) = (uint8_t)r1;
L082dbb50:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 772)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 779)) = (uint8_t)r1;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 784)) = (uint16_t)r2;
L082dbb60:
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    goto L082dba9e;
    return r0;
}
