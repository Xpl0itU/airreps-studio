/*
 * app_fn_08281b3c -- S865 stock function at 0x08281B3C. Not a census row: a Ghidra-only entry in the CM4 app segment, adjudicated as an out-of-census candidate.
 *
 * C conversion (Task GE, 2026-12-22) -- promoted to C-byte:
 * byte-identical: gcc15@-Os.
 * Proof (ae2_probe ladder, fresh Task GE run, 2026-12-22):
 * the compiled candidate reproduces the original bytes
 * exactly under every listed build; acceptance is the
 * byte compare, stronger than the behavioural gate.
 * Candidate generated locally by tools/gen_band.py (nat backend);
 * source of record for the proof is
 * cwork/fp-band1/nat/fn_08281b3c__08281b3c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08281b3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 3)) = (uint8_t)(a1 >> 24);
    *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 2)) = (uint8_t)(a1 >> 16);
    *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 1)) = (uint8_t)(a1 >> 8);
    *(uint8_t *)(((uint8_t *)(uintptr_t)a0)) = (uint8_t)a1;
    return a0;
}
