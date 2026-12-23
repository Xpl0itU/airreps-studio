/*
 * app_fn_082b5590 -- S865 stock function at 0x082B5590. Not a census row: a Ghidra-only entry in the CM4 app segment, adjudicated as an out-of-census candidate.
 *
 * C conversion (Task GE, 2026-12-22) -- promoted to C-byte:
 * byte-identical: gcc15@-Os.
 * Proof (ae2_probe ladder, fresh Task GE run, 2026-12-22):
 * the compiled candidate reproduces the original bytes
 * exactly under every listed build; acceptance is the
 * byte compare, stronger than the behavioural gate.
 * Candidate generated locally by tools/gen_band.py (nat backend);
 * source of record for the proof is
 * cwork/fp-band1/nat/fn_082b5590__082b5590.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082b5590(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t1;
    uint32_t t2;
    uint32_t t3;
    uint32_t t4;
    t1 = *(uint16_t *)(((uint8_t *)(uintptr_t)a1 + 14));
    *(uint16_t *)(((uint8_t *)(uintptr_t)a0 + 288)) = (uint16_t)t1;
    t2 = *(uint16_t *)(((uint8_t *)(uintptr_t)a1 + 16));
    *(uint16_t *)(((uint8_t *)(uintptr_t)a0 + 290)) = (uint16_t)t2;
    t3 = *(uint16_t *)(((uint8_t *)(uintptr_t)a1 + 10));
    *(uint16_t *)(((uint8_t *)(uintptr_t)a0 + 292)) = (uint16_t)t3;
    t4 = *(uint16_t *)(((uint8_t *)(uintptr_t)a1 + 12));
    *(uint16_t *)(((uint8_t *)(uintptr_t)a0 + 294)) = (uint16_t)t4;
    return a0;
}
