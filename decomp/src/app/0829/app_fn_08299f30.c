/*
 * app_fn_08299f30 -- S865 stock function at 0x08299F30.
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
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 2 global fields); 103 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 3/3 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08299f30__08299f30.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e63e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08299eb4(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08299f30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08299f30;
L08299f30:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x14241D39u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000004u;
    r1 = r4;
    r0 = 0x374Eu;
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r3;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829a106;
L08299f50:
    r3 = 0x0830C01Cu;
    r8 = 0x14241CB8u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r7 = 0x14241C38u;
    r6 = 0x14241BB8u;
    r4 = r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000014u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = r1;
    r2 += 8;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r4 + 10));
    r0 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r4 = (uint32_t)_ea;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r2 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000020u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = r1;
    r2 += 8;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r1;
    r4 = r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 888) + 0x0000002Cu;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r4 + 20));
    r0 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r4 = (uint32_t)_ea;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = r1;
    r2 += 8;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r3 + 30));
    r0 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r3 = (uint32_t)_ea;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r4 = 0x14241D38u;
    r2 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000038u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = r1;
    r2 += 8;
    r1 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000008u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r3;
    r0 = 0x3741u;
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000004u;
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r3;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r3 = 0x0000002Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000004u;
    r1 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000044u;
    r0 = 0x374Du;
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r3;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000070u;
    r3 = r2 + sh_lsl(r3, 1u);
    r5 = 0x00000080u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + -92));
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000004u;
    r1 = r8;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000070u;
    r3 = r2 + sh_lsl(r3, 1u);
    r1 = r7;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + -68));
    r2 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000004u;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000070u;
    r3 = r2 + sh_lsl(r3, 1u);
    r1 = r6;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + -80));
    r2 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000004u;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000070u;
    r5 = 0x14241B38u;
    r4 = 0xB0010000u;
    r3 = r2 + sh_lsl(r3, 1u);
    r1 = r5;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + -56));
    r2 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000004u;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2416));
    r2 = *(volatile uint8_t *)((_frame + 897));
    r3 = (r3 & ~0x000000FFu) | ((r2 << 0) & 0x000000FFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2416)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2416));
    r2 = *(volatile uint8_t *)((_frame + 896));
    r3 = (r3 & ~0x0000FF00u) | ((r2 << 8) & 0x0000FF00u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2416)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2543));
    r2 = *(volatile uint8_t *)((_frame + 901));
    r3 = (r3 & ~0x000000FFu) | ((r2 << 0) & 0x000000FFu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2543)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2544));
    r2 = *(volatile uint8_t *)((_frame + 900));
    r3 = (r3 & ~0x000000FFu) | ((r2 << 0) & 0x000000FFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2544)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2544));
    r2 = *(volatile uint8_t *)((_frame + 903));
    r3 = (r3 & ~0x0000FF00u) | ((r2 << 8) & 0x0000FF00u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2544)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2544));
    r2 = *(volatile uint8_t *)((_frame + 902));
    r3 = (r3 & ~0x00FF0000u) | ((r2 << 16) & 0x00FF0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2544)) = (uint32_t)r3;
    r2 = *(volatile uint8_t *)((_frame + 905));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2544));
    r3 = (r3 & ~0xFF000000u) | ((r2 << 24) & 0xFF000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2544)) = (uint32_t)r3;
    r2 = *(volatile uint8_t *)((_frame + 904));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2548));
    r3 = (r3 & ~0x000000FFu) | ((r2 << 0) & 0x000000FFu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2548)) = (uint8_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000044u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2424)) = (uint32_t)r8;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2440)) = (uint32_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2420)) = (uint32_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2436)) = (uint32_t)r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2428)) = (uint32_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2444)) = (uint32_t)r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2432)) = (uint32_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2448)) = (uint32_t)r5;
    r0 = ext_08299eb4(r0, r1, r2, r3);
    r3 = 0x0195u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2484)) = (uint16_t)r3;
    r3 = 0x00000196u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2486)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2416));
    r3 = (r3 | 0x00010000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2416)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2416));
    r3 = (r3 | 0x10000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2416)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2416));
    r3 = (r3 | 0x20000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2416)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2416));
    r3 = (r3 | 0x40000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2416)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2416));
    r3 = (r3 | 0x80000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2416)) = (uint32_t)r3;
L0829a106:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
