/*
 * app_fn_081e47e8 -- S865 stock function at 0x081E47E8.
 *
 * C conversion (Task FQ, 2026-12-19) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task FQ run, 2026-12-19): byte ladder across GCC
 * 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0 (no byte-identical build); semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 3/3 (full).
 * Candidate generated locally by tools/gen_band.py (nat backend);
 * source of record for the proof is
 * cwork/fp-band1/nat/fn_081e47e8__081e47e8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e47e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 > 0x00000002u) {
        return a0;
    }
    return (a0 & 0xFFu);
}
