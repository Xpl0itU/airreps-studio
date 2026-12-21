/*
 * app_fn_082B7C76 -- S865 stock function at 0x082B7C76.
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
 * (8 pointer-arg accesses, 8 arg fields, 0 global fields); pointer arguments were seeded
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
 * section extraction). 29 formed cases
 * completed on the original and compared identical on
 * the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 6/6 (full).
 * Candidate of record from Task FV's dual-source probe
 * (winning source: gen_band); source of record for the
 * proof is cwork/fv/cand/sim/fn_082b7c76__082b7c76.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_082b7ad8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082b7c76(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082b7c76;
L082b7c76:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r6 = r0 + 0x00000014u;
    r8 = r0 + 0x0000001Cu;
L082b7c84:
    { int64_t _d = (int64_t)(r6) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r8)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b7c8e;
L082b7c88:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r6 += 4;
    if (r5 != 0) goto L082b7c92;
L082b7c8e:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082b7c92:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 76));
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r1 - r2 * r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24)) = (uint32_t)r3;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 84));
    r1 = r7;
    r0 = ext_082b7ad8(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 22)) = (uint16_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 21)) = (uint8_t)r7;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 39));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b7c84;
L082b7cb8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 104));
    r0 = (r0 ^ r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 108));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 36)) = (uint32_t)r3;
    goto L082b7c84;
    return r0;
}
