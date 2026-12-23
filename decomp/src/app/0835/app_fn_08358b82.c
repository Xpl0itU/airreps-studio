/*
 * app_fn_08358b82 -- S865 stock function at 0x08358B82. Not a census row: a Ghidra-only entry in the CM4 app segment, adjudicated as an out-of-census candidate.
 *
 * C conversion (Task GE, 2026-12-22) -- promoted to C-byte:
 * byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1.
 * Proof (ae2_probe ladder, fresh Task GE run, 2026-12-22):
 * the compiled candidate reproduces the original bytes
 * exactly under every listed build; acceptance is the
 * byte compare, stronger than the behavioural gate.
 * Candidate generated locally by tools/gen_band.py (nat backend);
 * source of record for the proof is
 * cwork/fp-band1/nat/fn_08358b82__08358b82.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08358b82(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t1;
    uint32_t t2;
    t1 = *(uint32_t *)(((uint8_t *)(uintptr_t)a0 + 136));
    t2 = *(uint32_t *)(((uint8_t *)(uintptr_t)a0 + 176));
    return ((((t1 - t2) ^ 0x08000000u) >> 27) & 0x00000001u);
}
