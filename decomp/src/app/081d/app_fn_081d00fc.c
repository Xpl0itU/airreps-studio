/*
 * app_fn_081d00fc -- S865 stock function at 0x081D00FC.
 *
 * C conversion (Task NC1B, 2026-12-29) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task NC1B run, 2026-12-29):
 * 36 formed cases completed on the original and
 * compared identical on the candidate, zero failures. Block
 * coverage 4/4 (full).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes).
 * Joint steering drew 1 case(s); steering drew 0 case(s).
 * Candidate: cwork/fv/cand/sim/fn_081d00fc__081d00fc.c (gen_band sim backend),
 * build gcc13@-Os; source of record
 * for the proof is cwork/cwork/fv/cand/sim/fn_081d00fc__081d00fc.c.
 * Note: the Task FV extended divergence was proven a
 * compare-environment artefact of the Ghidra candidate
 * (self-referential pool deref overlaid by its own blob);
 * this sim candidate passes the full gate (RESULTS-NC1B §2).
 */
/*
 * fn_081d00fc — S865 CM4 image, flash 0x081D00FC, 52 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x081d00fc  push {r0, r1, r2, r4, r5, lr}
 *   0x081d00fe  ands r5, r0, #0xe0
 *   0x081d0102  mov r4, r0
 *   0x081d0104  bne #0x81d012a
 *   0x081d0106  add r0, sp, #4
 *   0x081d0108  bl #0x8309fb0
 *   0x081d010c  ldr r2, [pc, #0x20]
 *   0x081d010e  movs r0, #1
 *   0x081d0110  ldr r3, [r2]
 *   0x081d0112  uxtb r4, r4
 *   0x081d0114  lsl.w r4, r0, r4
 *   0x081d0118  bic.w r4, r3, r4
 *   0x081d011c  str r4, [r2]
 *   0x081d011e  ldr r0, [sp, #4]
 *   0x081d0120  bl #0x830a390
 *   0x081d0124  mov r0, r5
 *   0x081d0126  add sp, #0xc
 *   0x081d0128  pop {r4, r5, pc}
 *   0x081d012a  mvn r0, #3
 *   0x081d012e  b #0x81d0126
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309fb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a390(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_081d00fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d00fc;
L081d00fc:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = (r0 & 0x000000E0u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (!fZ) goto L081d012a;
L081d0106:
    r0 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r0 = ext_08309fb0(r0, r1, r2, r3);
    r2 = 0xA2210000u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r4 = r4 & 0xFFu;
    r4 = r0 << (r4 & 0xFFu);
    r4 = (r3 & ~r4);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r4;
    r0 = *(volatile uint32_t *)((_frame + 1004));
    r0 = ext_0830a390(r0, r1, r2, r3);
    r0 = r5;
L081d0126:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081d012a:
    r0 = ~0x00000003u;
    goto L081d0126;
    return r0;
}
