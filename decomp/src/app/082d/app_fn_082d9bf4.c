/*
 * app_fn_082d9bf4 -- S865 stock function at 0x082D9BF4.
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
 * coverage 4/4 (full).
 * Candidate generated locally by tools/gen_band.py (nat backend);
 * source of record for the proof is
 * cwork/fp-band1/nat/fn_082d9bf4__082d9bf4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d9bf4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t1;
    if ((a0 & 0x00000001u) == 0) {
        return (a0 & 0x00000001u);
    }
    t1 = *(uint8_t *)(((uint8_t *)(uintptr_t)0x04025B98u + 855));
    if (t1 == 0) {
        return t1;
    }
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x04025B98u + 855)) = (uint8_t)(t1 - 0x00000001u);
    return 0x00000001u;
}
