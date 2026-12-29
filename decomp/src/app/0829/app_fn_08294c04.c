/*
 * app_fn_08294c04 -- S865 stock function at 0x08294C04.
 *
 * C conversion (Task MU, 2026-12-29) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task MU run, 2026-12-29): this
 * record entered Task MU in the coverage-partial
 * 1-2-uncovered-block tail (a diagnosed stay of
 * Task HB).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix): the
 * input structure was derived from the function's own
 * instruction stream (15 pointer-arg accesses, 4 arg fields, 1 global fields); 66 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 18/18 (full).
 * Joint steering drew 4 case(s) under the extended search (depth 12, budget 48).
 * Steering provenance (Task GI extensions): pointer-value steering (E-PTRVAL).
 * Steering drew 7 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08294c04__08294c04.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285194(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285384(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082853de(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285ea8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082943e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08294bc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08294dc0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08294c04(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08294c04;
L08294c04:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r6 = r1;
    r4 = r2;
    if (r2 != 0) goto L08294c1e;
L08294c10:
    r2 = 0x060E2B57u;
    r3 = 0x0000004Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000052u;
    r0 = r4;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08294c1e:
    r1 = 0x0602A2B8u;
    r0 = 0x0830F7C8u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r5 != 0) goto L08294c76;
L08294c2c:
    r3 = 0x00000052u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0832E202u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r0 = r5;
    r0 = ext_082824b0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint32_t)r5;
    r3 = (r3 & ~0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    if (r3 == 0) goto L08294ca2;
L08294c4a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = ext_082853de(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint32_t)r0;
    r0 = r4;
    r0 = ext_08285ea8(r0, r1, r2, r3);
    r1 = r0;
    r0 = r4;
    r0 = ext_08294bc0(r0, r1, r2, r3);
    r3 = 0x03FFFFF2u;
    r0 = (r0 & ~0x00000008u);
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08294c72;
L08294c6a:
    r1 = 0x08294A65u;
    r0 = r4;
    r0 = ext_08294dc0(r0, r1, r2, r3);
L08294c72:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08294c76:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08294cbc;
L08294c7a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x0000000Au;
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x0000000Cu;
    r0 = ext_08285194(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 994));
    r2 = *(volatile uint32_t *)((_frame + 996));
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000010u;
    r0 = ext_08285384(r0, r1, r2, r3);
    if (r0 == 0) goto L08294ca6;
L08294ca0:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08294ca2:
    r0 = 0x03FFFFF1u;
    goto L08294caa;
L08294ca6:
    r3 = *(volatile uint32_t *)((_frame + 1000));
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
L08294caa:
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r0;
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000010u;
    r1 = 0x00000007u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    *(volatile uint8_t *)((_frame + 1004)) = (uint8_t)r5;
    r0 = ext_082943e8(r0, r1, r2, r3);
    goto L08294c72;
L08294cbc:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08294c72;
L08294cc0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41));
    r3 = sh_lsl(r3, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08294ce4;
L08294cc8:
    r3 = 0x00000086u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0832E202u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41));
    r3 = (r3 & ~0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint32_t)r3;
L08294ce4:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = 0x03FFFFF9u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08294c72;
L08294cec:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08294caa;
    return r0;
}
