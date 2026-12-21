/*
 * app_fn_0824662C -- S865 stock function at 0x0824662C.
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
 * (2 pointer-arg accesses, 1 arg fields, 2 global fields); pointer arguments were seeded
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
 * section extraction). 79 formed cases
 * completed on the original and compared identical on
 * the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 9/9 (full).
 * Candidate of record from Task FV's dual-source probe
 * (winning source: gen_band); source of record for the
 * proof is cwork/fv/cand/sim/fn_0824662c__0824662c.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_082444a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082444bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082454c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08245c34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0824662c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0824662c;
L0824662c:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = 0x1423A6B0u;
    r5 = r0;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r6 = r1;
    r1 = 0x0542u;
    *(volatile uint32_t *)((_frame + 984)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r4;
    r0 = ext_082454c8(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24)) = (uint32_t)r7;
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000014u;
    r0 = ext_082444a8(r0, r1, r2, r3);
    r1 = r5 + 0x00000011u;
    r0 = r5 + 0x00000010u;
    r0 = ext_082444bc(r0, r1, r2, r3);
    r0 = 0x1423ABF4u;
    r1 = 0x08316E1Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r4;
    r3 = *(volatile uint32_t *)((_frame + 984));
    r2 = *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4);
    r7 = 0x0000000Cu;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08246668:
    { int64_t _d = (int64_t)(r4) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Cu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824667e;
L0824666c:
    r12 = r4 + 0x00000001u;
    r4 = r7 * r4;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r1));
    { int64_t _d = (int64_t)(lr_) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r6)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824669a;
L0824667a:
    r4 = r4 + r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r4;
L0824667e:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    if (r1 == 0) goto L0824669e;
L08246682:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 19));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)((_frame + 1024));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r1;
    r0 = r5;
    r1 = r6;
    r0 = ext_08245c34(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08246696:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0824669a:
    r4 = r12;
    goto L08246668;
L0824669e:
    r0 = 0xFFFFFFFFu;
    goto L08246696;
    return r0;
}
