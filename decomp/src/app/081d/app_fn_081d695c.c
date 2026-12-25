/*
 * app_fn_081d695c -- S865 stock function at 0x081D695C.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 17 global fields); 36 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 6/6 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081d695c__081d695c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d4da8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d6164(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d62b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d63e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d6524(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d6654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d678c(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_081d695c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d695c;
L081d695c:
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 968);
    r0 = 0x00000154u;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d6a38;
L081d6970:
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r0 = 0x0165u;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d6a38;
L081d6980:
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000020u;
    r0 = 0x0173u;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d6a38;
L081d6990:
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r0 = 0x0181u;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d6a38;
L081d69a0:
    r3 = 0x14209F12u;
    r1 = *(volatile uint16_t *)((_frame + 969));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint16_t)r1;
    r2 = ~0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r1 = 0x00000068u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
    r2 = *(volatile uint16_t *)((_frame + 971));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint16_t)r2;
    r3 = 0x14209F06u;
    r2 = *(volatile uint16_t *)((_frame + 985));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)((_frame + 987));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)r2;
    r2 = *(volatile uint16_t *)((_frame + 988));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)((_frame + 990));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint8_t)r2;
    r2 = *(volatile uint16_t *)((_frame + 1001));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)((_frame + 1003));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r2;
    r2 = *(volatile uint16_t *)((_frame + 1004));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)((_frame + 1006));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 976));
    r3 = 0x14209F30u;
    r2 = (r2 >> 8) & 0x0000FFFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r2;
    r1 = *(volatile uint8_t *)((_frame + 980));
    r2 = *(volatile uint8_t *)((_frame + 979));
    r2 = (r2 | sh_lsl(r1, 8u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint16_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 980));
    r2 = (r2 >> 8) & 0x0000FFFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint16_t)r2;
    r0 = ext_081d6164(r0, r1, r2, r3);
    r0 = ext_081d62b4(r0, r1, r2, r3);
    r0 = ext_081d63e4(r0, r1, r2, r3);
    r0 = ext_081d6524(r0, r1, r2, r3);
    r0 = ext_081d6654(r0, r1, r2, r3);
    r0 = 0x200Au;
    r0 = ext_081d678c(r0, r1, r2, r3);
    r0 = 0x200Bu;
    r0 = ext_081d678c(r0, r1, r2, r3);
L081d6a38:
    return r0; /* ldr pc, [sp..] */
    return r0;
}
