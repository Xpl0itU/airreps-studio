/*
 * app_fn_08344d3c -- S865 stock function at 0x08344D3C.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 11 global fields); 72 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 27/27 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08344d3c__08344d3c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342ea8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08342ef8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083661a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083665f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366718(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366728(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08344d3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08344d3c;
L08344d3c:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x1420B5F4u;
    r7 = 0x1422F5FCu;
    r4 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r8 = lr_;
    r0 = ext_08342ea8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    if (r3 != 0) goto L08344d8e;
L08344d52:
    r3 = 0x1420B5FCu;
    r2 = 0x1422F610u;
    r1 = sh_lsl(r3, 0x0000001Du);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = r3 + 0x00000007u;
    }
    if (!fZ) {
        r3 = (r3 & ~0x00000007u);
    }
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint32_t)r1;
    r2 = 0x1422F5ECu;
    r2 = (r2 & ~0x00000007u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = r1;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r2)) + 4) = r1;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3)) + 4) = r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r2;
    r2 = 0x1420B5F8u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r3 = 0x1422F604u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r1;
    r3 = 0x1422F600u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r1;
    r3 = 0x80000000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
    r0 = ext_08366718(r0, r1, r2, r3);
L08344d8e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = (r3 & r4);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08344e66;
L08344d94:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x00000012u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000012u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if ((fC && !fZ)) goto L08344e64;
L08344d9a:
    { uint64_t _s = (uint64_t)(r4) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r2 = sh_lsl(r4, 0x0000001Du);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fZ) goto L08344dac;
L08344da0:
    r2 = (r4 & ~0x00000007u);
    { uint64_t _s = (uint64_t)(r2) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r4)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08344e64;
L08344daa:
    r4 = r2;
L08344dac:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08344e66;
L08344db0:
    r3 = 0x1422F600u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r4)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r3;
    if (!fC) goto L08344e66;
L08344dba:
    r3 = 0x1422F610u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
L08344dbe:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { int64_t _d = (int64_t)(r2) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r4)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08344dca;
L08344dc4:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08344e5e;
L08344dca:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r2) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r5)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08344e66;
L08344dd0:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint32_t)r8;
    r6 = r2 + 0x00000010u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08344e0e;
L08344de6:
    r8 = r5 + r4;
    _res = (r8 & 0x00000007u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08344dfe;
L08344df0:
    r1 = 0x060176F9u;
    r2 = 0x0121u;
    r0 = r1 + 0x0000004Cu;
    r0 = ext_083665f8(r0, r1, r2, r3);
L08344dfe:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 4)) = (uint32_t)r3;
    r0 = r8;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r4;
    r0 = ext_08366728(r0, r1, r2, r3);
L08344e0e:
    r1 = 0x1422F604u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9)) = (uint32_t)r3;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r3;
    }
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x1422F608u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
L08344e36:
    r0 = *(volatile uint32_t *)((_frame + 988));
    r0 = ext_08342ef8(r0, r1, r2, r3);
    if (r6 != 0) goto L08344e44;
L08344e3e:
    if (r4 == 0) goto L08344e44;
L08344e40:
    r0 = ext_083661a8(r0, r1, r2, r3);
L08344e44:
    r3 = sh_lsl(r6, 0x0000001Du);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fZ) goto L08344e56;
L08344e48:
    r1 = 0x06017786u;
    r2 = 0x00000164u;
    r0 = r1 + 0x0000004Cu;
    r0 = ext_083665f8(r0, r1, r2, r3);
L08344e56:
    r0 = r6;
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L08344e5e:
    r3 = r5;
    r5 = r2;
    goto L08344dbe;
L08344e64:
    r4 = r3;
L08344e66:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08344e36;
    return r0;
}
