/*
 * app_fn_0823D6BC -- S865 stock function at 0x0823D6BC.
 *
 * C conversion (Task FX, 2026-12-21) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task FX run, 2026-12-21): this record was one of the
 * 2,552 band-4 rows whose original faulted / never
 * returned on the flat synthetic inputs of Task FV's
 * dual-source probe (no-comparable-cases). Formed-input
 * generation (tools/ft_formed.py, Task FT's mechanism at
 * stratum scale): the input structure was derived from
 * the function's own instruction stream
 * (1 pointer-arg accesses, 1 arg fields, 3 global fields); pointer arguments were seeded
 * with self-consistent formed buffers (pointer fields at
 * formed sub-buffers, scalar/count fields at small
 * profile values, counts matching touched extents,
 * global state fields seeded by absolute pokes where the
 * function's contract reads them). The candidate was
 * built with the Task FW fixes enabled
 * (-fno-isolate-erroneous-paths-dereference and
 * -fno-delete-null-pointer-checks, so GCC does not trap
 * a rendered dereference it can prove invalid; the
 * 2-mod-4 literal-pool prefix surgery where the address
 * requires it; and the VMA link build, so relocations
 * are applied instead of silently dropped by unlinked
 * section extraction). 28 formed cases
 * completed on the original and compared identical on
 * the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 8/8 (full).
 * Candidate of record from Task FV's dual-source probe
 * (winning source: gen_band); source of record for the
 * proof is cwork/fv/cand/sim/fn_0823d6bc__0823d6bc.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081dad10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823d6bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0823d6bc;
L0823d6bc:
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    if (fZ) goto L0823d6dc;
L0823d6c2:
    { int64_t _d = (int64_t)(r1) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000005u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823d6ea;
L0823d6c6:
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823d6f6;
L0823d6ca:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r1 = 0x14239F4Au;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = r1 + (r3 & 0xFFu);
    r4 = r3 & 0xFFu;
    r0 = ext_081dad10(r0, r1, r2, r3);
    goto L0823d6e6;
L0823d6dc:
    r3 = 0x14239EFCu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 78)) = (uint8_t)r2;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0823d6e6:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L0823d6ea:
    r3 = 0x14239EFCu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 83)) = (uint8_t)r2;
    r4 = r1;
    goto L0823d6e6;
L0823d6f6:
    r1 = 0x0609E948u;
    r2 = 0x000001A0u;
    r0 = r1 + 0x0000004Au;
    r0 = ext_08267e20(r0, r1, r2, r3);
    r4 = 0x000000FFu;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0823d6e6;
    return r0;
}
