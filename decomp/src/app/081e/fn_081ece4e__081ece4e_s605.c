/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081ece4e — S605 CM4 image, flash 0x081ECE4E, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081ece4e__081ece4e.c.
 *
 * Original disassembly:
 *   cmp r0, #0xff
 *   it ne
 *   andne.w r0, r0, #0x7f
 *   b.w ext_081ec088
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ec088(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ece4e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;

    if (a0 != 0xff) {
        r0 = a0 & 0x7f;
    }
    return ext_081ec088(r0, a1, a2, a3);
}
