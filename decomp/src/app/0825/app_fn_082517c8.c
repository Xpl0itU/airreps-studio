/*
 * app_fn_082517c8 -- S865 stock function at 0x082517C8.
 *
 * C conversion (Task GE, 2026-12-22) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GE run, 2026-12-22): the seeded flat-fill corpora
 * produced no comparable case for this record (the
 * original faults / never returns on flat inputs).
 * Formed-input generation (tools/ft_formed.py, with the
 * Task FW build fixes, the Task FY compare fixes and
 * Task FZ joint steering enabled): the input structure
 * was derived from the function's own instruction stream
 * (0 pointer-arg accesses, 0 arg fields, 0 global fields); 36 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 3/3 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (nat backend);
 * source of record for the proof is
 * cwork/fp-band1/nat/fn_082517c8__082517c8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08251738(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08251738(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082517c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t c1;
    if (a1 != 0x00000006u) {
        return 0x00000000u;
    }
    c1 = ext_08251738(a2, a3, a2, a3);
    return 0x00000000u;
}
