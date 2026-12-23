/*
 * app_fn_0828bcbc -- S865 stock function at 0x0828BCBC. Not a census row: a Ghidra-only entry in the CM4 app segment, adjudicated as an out-of-census candidate.
 *
 * C conversion (Task GE, 2026-12-22) -- promoted to C-byte:
 * byte-identical: gcc13@-Os, gcc15@-Os.
 * Proof (ae2_probe ladder, fresh Task GE run, 2026-12-22):
 * the compiled candidate reproduces the original bytes
 * exactly under every listed build; acceptance is the
 * byte compare, stronger than the behavioural gate.
 * Candidate generated locally by tools/gen_band.py (nat backend);
 * source of record for the proof is
 * cwork/fp-band1/nat/fn_0828bcbc__0828bcbc.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828bcbc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t1;
    uint32_t t2;
    uint32_t t3;
    uint32_t t4;
    t1 = *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 6));
    if (t1 == 0) {
        return 0x00000001u;
    }
    t2 = *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 5));
    if (t2 == 0) {
        return 0x00000001u;
    }
    t3 = *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 4));
    if (t3 == 0) {
        return 0x00000001u;
    }
    t4 = *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 3));
    return ((t4 ? (uint32_t)__builtin_clz(t4) : 32u) >> 5);
}
