/*
 * app_fn_0833A540 -- S865 stock function at 0x0833A540.
 *
 * C conversion (Task FT, 2026-12-20) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task FT run, 2026-12-20): the seeded flat-fill corpora
 * produced no comparable case for this record in its band
 * (the original faults / never returns on flat inputs).
 * Formed-input generation (tools/ft_formed.py): the input
 * structure was derived from the function's own instruction
 * stream (0 pointer-arg accesses, 0 arg fields, 1 global fields); pointer arguments were
 * seeded with self-consistent formed buffers (pointer
 * fields at formed sub-buffers, scalar/count fields at
 * small profile values, counts matching touched extents,
 * global state fields seeded by absolute pokes where the
 * function's contract reads them). 11 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 3/3 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * cwork/fp-band1/sim/fn_0833a540__0833a540.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833a540(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0833a540;
L0833a540:
    r3 = 0x142096B6u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r3 = 0xA0070000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 68));
    r2 = (r2 & ~0x03000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 68)) = (uint32_t)r2;
L0833a550:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 68));
    _res = (r2 & 0x18000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0833a550;
L0833a558:
    return r0;
    return r0;
}
