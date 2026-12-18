/*
 *
 * Conversion proof (Task AE2, 2026-12-13): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tool: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-bulk.json.
 * arith_orr_r0_r0_imm0x10000000__081d0362 — S865 CM4 image, flash 0x081D0362, 6 bytes, leaf.
 * GENERATED candidate (tools/gen_bulk.py) from the original:
 *   orr r0, r0, #0x10000000
 *   bx lr
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>

uint32_t arith_orr_r0_r0_imm0x10000000__081d0362(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return (a0 | 268435456);
}
