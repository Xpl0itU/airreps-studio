/*
 * app_fn_08239d98 -- S865 stock function at 0x08239D98. Not a census row: a Ghidra-only entry in the CM4 app segment, adjudicated as an out-of-census candidate.
 *
 * C conversion (Task GE, 2026-12-22) -- promoted to C-byte:
 * byte-identical: gcc13@-Os, gcc15@-Os.
 * Proof (ae2_probe ladder, fresh Task GE run, 2026-12-22):
 * the compiled candidate reproduces the original bytes
 * exactly under every listed build; acceptance is the
 * byte compare, stronger than the behavioural gate.
 * Candidate generated locally by tools/gen_band.py (nat backend);
 * source of record for the proof is
 * cwork/fp-band1/nat/fn_08239d98__08239d98.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08239d98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t1;
    uint32_t t2;
    uint32_t t3;
    uint32_t t4;
    uint32_t t5;
    if (a0 == 0) {
        return 0xFFFFFFFFu;
    }
    t1 = *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 25));
    if (t1 != 0x00000003u) {
        return 0xFFFFFFFFu;
    }
    t2 = *(uint32_t *)(((uint8_t *)(uintptr_t)a0 + 28));
    t3 = *(uint8_t *)(((uint8_t *)(uintptr_t)t2 + 58));
    *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 44)) = (uint8_t)t3;
    t4 = *(uint32_t *)(((uint8_t *)(uintptr_t)t2 + 60));
    *(uint32_t *)(((uint8_t *)(uintptr_t)a0 + 48)) = (uint32_t)t4;
    t5 = *(uint32_t *)(((uint8_t *)(uintptr_t)a0 + 104));
    *(uint32_t *)(((uint8_t *)(uintptr_t)a0 + 36)) = (uint32_t)t5;
    *(uint32_t *)(((uint8_t *)(uintptr_t)a0 + 84)) = (uint32_t)0x00000000u;
    return 0x00000000u;
}
