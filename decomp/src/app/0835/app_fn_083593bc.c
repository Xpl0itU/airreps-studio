/*
 * app_fn_083593BC -- S865 stock function at 0x083593BC.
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
 * (6 pointer-arg accesses, 4 arg fields, 0 global fields); pointer arguments were seeded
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
 * section extraction). 31 formed cases
 * completed on the original and compared identical on
 * the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 7/7 (full).
 * Candidate of record from Task FV's dual-source probe
 * (winning source: gen_band); source of record for the
 * proof is cwork/fv/cand/sim/fn_083593bc__083593bc.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342ba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_083593bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L083593bc;
L083593bc:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 68));
    r6 = r0;
    r5 = r1;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = 0x1F02u;
    r8 = 0x00000002u;
    r10 = r1 + 0x00000001u;
L083593d4:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 6));
    r3 = r7 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L083593e0;
L083593dc:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L083593e0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    if (r3 != 0) goto L08359402;
L083593e4:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 204)) = (uint8_t)r8;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r10;
    r0 = r4 + 0x000000CDu;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 210)) = (uint16_t)r3;
L083593fa:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 568));
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L083593d4;
L08359402:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 228)) = (uint8_t)r8;
    }
    if (fZ) {
        r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    }
    if (!fZ) {
        r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 229)) = (uint8_t)r3;
    }
    /* itee: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    }
    if (!fZ) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 228)) = (uint16_t)r9;
    }
    if (!fZ) {
        r3 = r3 + 0x00000001u;
    }
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 230)) = (uint16_t)r3;
    goto L083593fa;
    return r0;
}
