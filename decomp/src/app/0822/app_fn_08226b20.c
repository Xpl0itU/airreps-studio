/*
 * app_fn_08226b20 -- S865 stock function at 0x08226B20.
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
 * cwork/fp-band1/sim/fn_08226b20__08226b20.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822644c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t fn_08226b20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08226b20;
L08226b20:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r8 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000010u;
    r5 = r0;
    r10 = r1;
    r2 = 0x000000C0u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x14235220u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08226b4e;
L08226b42:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    if (r4 == 0) goto L08226b4e;
L08226b48:
    if (r3 != 0) goto L08226b68;
L08226b4a:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if (fZ) goto L08226b68;
L08226b4e:
    *(volatile uint32_t *)((_frame + 784)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 784)) + 4) = r5;
    r0 = 0x08338908u;
    r1 = 0x0608AE69u;
    r3 = r10;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0xFFFFFFFFu;
L08226b62:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L08226b68:
    *(volatile uint8_t *)((_frame + 800)) = (uint8_t)r5;
    if (r3 == 0) goto L08226b74;
L08226b6e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    *(volatile uint8_t *)((_frame + 801)) = (uint8_t)r3;
L08226b74:
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = 0x00000001u;
    r5 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000064u;
    r6 = r10 + 0x00000004u;
L08226b80:
    r2 = r7 & 0xFFu;
    r2 = r9 << (r2 & 0xFFu);
    r2 = (r2 & r4);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = (r4 & ~r2);
    if (r2 == 0) goto L08226ba8;
L08226b8e:
    r3 = *(volatile uint32_t *)((_frame + 880));
    { int64_t _d = (int64_t)(r2) - (0x00000080u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000080u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 | r2);
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    if (fZ) goto L08226bf4;
L08226b9a:
    if ((fC && !fZ)) goto L08226bc6;
L08226b9c:
    { int64_t _d = (int64_t)(r2) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000008u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08226bd6;
L08226ba0:
    { int64_t _d = (int64_t)(r2) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000010u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08226bec;
L08226ba4:
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08226bec;
L08226ba8:
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08226b80;
L08226bae:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 788)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 788)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r8;
    r3 = 0x00000019u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4;
    r1 = r4;
    r0 = ext_0822644c(r0, r1, r2, r3);
    r0 = r4;
    goto L08226b62;
L08226bc6:
    { int64_t _d = (int64_t)(r2) - (0x00002000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00002000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08226bfe;
L08226bcc:
    { int64_t _d = (int64_t)(r2) - (0x00008000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00008000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08226ba8;
L08226bd2:
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08226bee;
L08226bd6:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 4));
    *(volatile uint16_t *)((_frame + 884)) = (uint16_t)r3;
    r2 = 0x00000054u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r10 + 0x00000008u;
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000068u;
L08226be6:
    r0 = ext_08309de0(r0, r1, r2, r3);
    goto L08226ba8;
L08226bec:
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08226bee:
    r1 = r6;
    r0 = r5;
    goto L08226be6;
L08226bf4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 4));
    *(volatile uint8_t *)((_frame + 884)) = (uint8_t)r3;
    goto L08226ba8;
L08226bfe:
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 4);
    r2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 8);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 4) = r1;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 8) = r2;
    goto L08226ba8;
    return r0;
}
