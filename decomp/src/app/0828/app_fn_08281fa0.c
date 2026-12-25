/*
 * app_fn_08281fa0 -- S865 stock function at 0x08281FA0.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GJ run, 2026-12-23): the seeded flat-fill corpora
 * produced no comparable case for this record (the
 * original faults / never returns on flat inputs), or
 * left its coverage partial. Formed-input generation
 * (tools/ft_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (6 pointer-arg accesses, 0 arg fields, 10 global fields); 57 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 25/25 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08281fa0__08281fa0.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281f64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281f98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08297278(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08297280(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t fn_08281fa0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08281fa0;
L08281fa0:
    *(uint32_t *)(_frame + 992) = r3;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x142416FCu;
    r9 = 0x142416F4u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r8 = 0x142416F8u;
    r7 = r0;
    r4 = r1;
    r5 = r2;
    if (r3 == 0) goto L08281fbe;
L08281fb8:
    r3 = 0x14241898u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 != 0) goto L08281fde;
L08281fbe:
    r1 = 0x14241898u;
    r0 = 0x142416FCu;
    r0 = ext_08281f64(r0, r1, r2, r3);
    r0 = ext_08281f98(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9)) = (uint32_t)r0;
    r0 = sh_lsr(r0, 0x00000010u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = sh_lsl(r0, 0x00000010u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000004u;
    }
    if (fZ) {
        r3 = 0x00000002u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8)) = (uint8_t)r3;
L08281fde:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08281ffc;
L08281fe6:
    r3 = 0xFFFEu;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08281ffc;
L08281fee:
    r2 = 0x060DED69u;
    r3 = 0x000000BDu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000045u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08281ffc:
    { int64_t _d = (int64_t)(r7) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000002u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0828200e;
L08282000:
    r2 = 0x060DEDC4u;
    r3 = 0x000000BFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000045u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0828200e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    if (r3 == 0) goto L08282024;
L08282012:
    r3 = 0x14241898u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L08282024;
L08282018:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    if (r3 == 0) goto L08282024;
L0828201e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    if (r3 != 0) goto L08282032;
L08282024:
    r2 = 0x060DEE26u;
    r3 = 0x000000C0u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000045u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08282032:
    r3 = sh_lsl(r5, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L08282040;
L08282036:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0828204e;
L08282040:
    r2 = 0x060DEEB0u;
    r3 = 0x000000C1u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000045u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0828204e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    r1 = 0x142416F4u;
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = r0 + r4;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r0 = r7;
    r0 = ext_08297278(r0, r1, r2, r3);
    r3 = 0x142418A8u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r7 << 2))) = (uint32_t)r0;
    r0 = ext_08297280(r0, r1, r2, r3);
    r3 = 0x142418B4u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r7) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000002u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    r3 = r5 - 0x00000004u;
    r1 = r7 << (0x00000002u & 0xFFu);
    if (fZ) goto L082820b6;
L08282082:
    r2 = r2 + r1;
    { int64_t _d = (int64_t)(r0) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000004u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint32_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 12)) = (uint32_t)r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20)) = (uint32_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    if (!fZ) goto L082820a2;
L08282090:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = r2 + r1;
    { uint64_t _s = (uint64_t)(r4) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + r3)) = (uint16_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint16_t)r3;
L082820a2:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    { uint64_t _s = (uint64_t)(r2) + (r1);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 64)) = (uint32_t)r3;
    if (r7 == 0) goto L082820d4;
L082820ac:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 52)) = (uint32_t)r3;
L082820ae:
    r2 = r2 + r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 76)) = (uint32_t)r3;
    r3 = *(uint32_t *)(_frame + 992);
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L082820b6:
    { int64_t _d = (int64_t)(r0) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000004u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 40)) = r4;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r2 + 40)) + 4) = r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 48)) = (uint32_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    if (!fZ) goto L082820a2;
L082820c2:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 40));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + r3)) = (uint16_t)r0;
    { uint64_t _s = (uint64_t)(r4) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 2)) = (uint16_t)r3;
    goto L082820a2;
L082820d4:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 52)) = (uint32_t)r5;
    goto L082820ae;
    return r0;
}
