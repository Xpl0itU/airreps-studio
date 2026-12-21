/*
 * app_fn_08259774 -- S865 stock function at 0x08259774.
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
 * (0 pointer-arg accesses, 0 arg fields, 1 global fields); pointer arguments were seeded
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
 * section extraction). 99 formed cases
 * completed on the original and compared identical on
 * the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 4/4 (full).
 * Candidate of record from Task FV's dual-source probe
 * (winning source: gen_band); source of record for the
 * proof is cwork/fv/cand/sim/fn_08259774__08259774.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08259774(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08259774;
L08259774:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = r0;
    r5 = r0;
    r4 = r1;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r1;
    r0 = 0x08339008u;
    r1 = 0x060B592Du;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000005u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0825979e;
L0825978c:
    switch (r5) {
    case 0: goto L08259796;
    case 1: goto L082597a2;
    case 2: goto L082597ae;
    case 3: goto L082597b8;
    case 4: goto L082597c4;
    case 5: goto L082597ce;
    default: return r0; }
L08259796:
    r3 = 0x1423B243u;
    r4 = (r4 & 0x0000007Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
L0825979e:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L082597a2:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r3 = 0x1423B243u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r4 = 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r4;
    goto L0825979e;
L082597ae:
    r3 = 0x1423B243u;
    r4 = (r4 & 0x0000007Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r4;
    goto L0825979e;
L082597b8:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r3 = 0x1423B243u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r4 = 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint8_t)r4;
    goto L0825979e;
L082597c4:
    r3 = 0x1423B243u;
    r4 = (r4 & 0x0000007Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r4;
    goto L0825979e;
L082597ce:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r3 = 0x1423B243u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r4 = 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r4;
    goto L0825979e;
    return r0;
}
