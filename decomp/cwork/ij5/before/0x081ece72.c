/*
 *
 * Conversion proof (Task AE2, 2026-12-13): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tool: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-bulk.json.
 * leaf_uxtb_bx__081ece72 — S865 CM4 image, flash 0x081ECE72, 4 bytes, leaf.
 * GENERATED candidate (tools/gen_bulk.py) from the original:
 *   uxtb r0, r0
 *   bx lr
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>

uint32_t leaf_uxtb_bx__081ece72(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return (a0 & 0xff);
}
