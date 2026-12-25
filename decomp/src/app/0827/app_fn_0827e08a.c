/*
 * app_fn_0827e08a -- S865 stock function at 0x0827E08A.
 *
 * C conversion (Task GU, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task GU run, 2026-12-25): this
 * record entered Task GU in the coverage-partial successor
 * pool (a diagnosed stay of an earlier tranche).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (1 pointer-arg accesses, 1 arg fields, 0 global fields); 28 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 5/5 (full).
 * Candidate generated locally by tools/gen_band.py (nat backend);
 * source of record for the proof is
 * cwork/fp-band1/nat/fn_0827e08a__0827e08a.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827e08a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t1;
    t1 = *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 85));
    if (t1 == 0) {
        return a0;
    }
    if (t1 == 0x00000001u) {
        return a0;
    }
    return 0x00000000u;
}
