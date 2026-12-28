/*
 * app_fn_0828F67C -- S865 stock function at 0x0828F67C.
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
 * (5 pointer-arg accesses, 4 arg fields, 1 global fields); pointer arguments were seeded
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
 * section extraction). 88 formed cases
 * completed on the original and compared identical on
 * the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 8/8 (full).
 * Candidate of record from Task FV's dual-source probe
 * (winning source: gen_band); source of record for the
 * proof is cwork/fv/cand/sim/fn_0828f67c__0828f67c.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828e7c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828f420(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0828f67c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828f67c;
L0828f67c:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 45));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 41));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 65));
    r4 = r0;
    if (!fZ) goto L0828f69e;
L0828f694:
    if (r1 == 0) goto L0828f69e;
L0828f696:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828f6b4;
L0828f69a:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828f6bc;
L0828f69e:
    *(volatile uint32_t *)((_frame + 992)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r3;
    r0 = 0x0830F7D5u;
    r1 = 0x06035040u;
    r3 = r2;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = 0x03FFFFF1u;
L0828f6b0:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828f6b4:
    r2 = 0x14241904u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 66)) = (uint16_t)r2;
L0828f6bc:
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r5;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 66));
    r1 = 0x06034FD4u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r0 = 0x0830F7D5u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 66)) = (uint16_t)r5;
    r0 = r4 + 0x00000030u;
    r0 = ext_0828e7c0(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    *(volatile uint8_t *)((_frame + 1004)) = (uint8_t)r0;
    r1 = 0x0000000Du;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    *(volatile uint16_t *)((_frame + 1006)) = (uint16_t)r5;
    r0 = ext_0828f420(r0, r1, r2, r3);
    goto L0828f6b0;
    return r0;
}
