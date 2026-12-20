/*
 * app_fn_0833d9ac -- S865 stock function at 0x0833D9AC.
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
 * cwork/fp-band1/nat/fn_0833d9ac__0833d9ac.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833d9ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t1;
    uint32_t t2;
    uint32_t t3;
    if (a0 != 0) {
        t1 = *(uint32_t *)(((uint8_t *)(uintptr_t)a0 + 48));
        return t1;
    }
    t2 = *(uint32_t *)(((uint8_t *)(uintptr_t)0x1420B108u));
    t3 = *(uint32_t *)(((uint8_t *)(uintptr_t)t2 + 48));
    return t3;
}
