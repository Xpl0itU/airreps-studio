/*
 * app_fn_082c0948 -- S865 stock function at 0x082C0948.
 *
 * C conversion (Task FS, 2026-12-20) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task FS run, 2026-12-20): byte ladder across GCC
 * 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0 (no byte-identical build); semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 25/25 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082c0948__082c0948.c.
 */
#include <stdint.h>
#include <stddef.h>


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
uint32_t fn_082c0948(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082c0948;
L082c0948:
    r3 = 0x142423D0u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r2 = sh_lsl(r2, 0x0000001Bu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082c0958;
L082c0950:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 54));
    r2 = sh_lsl(r2, 0x0000001Bu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082c0960;
L082c0958:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r2 &= ~0x00000002u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r2;
L082c0960:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r2 = sh_lsl(r2, 0x0000001Au);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082c096e;
L082c0966:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 54));
    r2 = sh_lsl(r2, 0x0000001Au);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082c0976;
L082c096e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r2 &= ~0x00000004u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r2;
L082c0976:
    r2 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r3 + 3)));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L082c0986;
L082c097e:
    r2 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r0 + 56)));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L082c098e;
L082c0986:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r2 &= ~0x00000008u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r2;
L082c098e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r2 = sh_lsl(r2, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082c099c;
L082c0994:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 57));
    r2 = sh_lsl(r2, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082c09a4;
L082c099c:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r2 &= ~0x00000010u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r2;
L082c09a4:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r2 = sh_lsl(r2, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082c09b2;
L082c09aa:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 57));
    r2 = sh_lsl(r2, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082c09ba;
L082c09b2:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r2 &= ~0x00000020u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r2;
L082c09ba:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    r2 = sh_lsl(r2, 0x0000001Au);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082c09c8;
L082c09c0:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 58));
    r2 = sh_lsl(r2, 0x0000001Au);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082c09d0;
L082c09c8:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1));
    r2 = (r2 & ~0x00000140u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1)) = (uint16_t)r2;
L082c09d0:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    r2 = sh_lsl(r2, 0x00000019u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082c09de;
L082c09d6:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 58));
    r2 = sh_lsl(r2, 0x00000019u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082c09e6;
L082c09de:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1));
    r2 = (r2 & ~0x00000280u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1)) = (uint16_t)r2;
L082c09e6:
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r3 + 5)));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L082c09f6;
L082c09ee:
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r0 + 58)));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L082c09fe;
L082c09f6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1));
    r3 = (r3 & ~0x00000003u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1)) = (uint8_t)r3;
L082c09fe:
    return r0;
    return r0;
}
