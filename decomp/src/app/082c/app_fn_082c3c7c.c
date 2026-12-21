/*
 * app_fn_082C3C7C -- S865 stock function at 0x082C3C7C.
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
 * (7 pointer-arg accesses, 3 arg fields, 0 global fields); pointer arguments were seeded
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
 * section extraction). 21 formed cases
 * completed on the original and compared identical on
 * the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 10/10 (full).
 * Candidate of record from Task FV's dual-source probe
 * (winning source: gen_band); source of record for the
 * proof is cwork/fv/cand/sim/fn_082c3c7c__082c3c7c.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd25e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082c3c7c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082c3c7c;
L082c3c7c:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r1;
    r12 = *(volatile uint32_t *)((_frame + 1024));
    r4 = *(volatile uint32_t *)((_frame + 1028));
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000008u;
    r7 = r0;
    r6 = r2;
    { uint64_t _s = (uint64_t)(r4) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r2 = r3;
    r0 = r1;
    r3 = r12 + 0x00000010u;
L082c3c98:
    { int64_t _d = (int64_t)(r3) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r12)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c3cc0;
L082c3c9c:
    r4 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000028u;
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000020u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r4;
    r0 = ext_081fd25e(r0, r1, r2, r3);
    r3 = r4;
    { uint64_t _s = (uint64_t)(r7) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
L082c3cae:
    { int64_t _d = (int64_t)(r2) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r7)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c3cd2;
L082c3cb2:
    r2 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000030u;
    r3 = r6 + 0x00000008u;
L082c3cb8:
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c3ce2;
L082c3cbc:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082c3cc0:
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r3 + -1));
    lr_ = *(volatile uint8_t *)(((uint8_t *)_ea));
    r3 = (uint32_t)_ea;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)lr_;
    r1 += 1;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r4 + -1));
    lr_ = *(volatile uint8_t *)(((uint8_t *)_ea));
    r4 = (uint32_t)_ea;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 15)) = (uint8_t)lr_;
    goto L082c3c98;
L082c3cd2:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r3 += 1;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r2 + -1));
    *(volatile uint8_t *)(((uint8_t *)_ea)) = (uint8_t)r0;
    r2 = (uint32_t)_ea;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r1 + -1));
    *(volatile uint8_t *)(((uint8_t *)_ea)) = (uint8_t)r0;
    r1 = (uint32_t)_ea;
    goto L082c3cae;
L082c3ce2:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += 1;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r3 + -1));
    *(volatile uint8_t *)(((uint8_t *)_ea)) = (uint8_t)r1;
    r3 = (uint32_t)_ea;
    goto L082c3cb8;
    return r0;
}
