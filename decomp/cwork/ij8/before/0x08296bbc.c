/*
 *
 * Conversion proof (Task AE2, 2026-12-13): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tool: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-bulk.json.
 * ret_const_0x13__08296bbc — S865 CM4 image, flash 0x08296BBC, 4 bytes, leaf.
 * GENERATED candidate (tools/gen_bulk.py) from the original:
 *   movs r0, #0x13
 *   bx lr
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>

uint32_t ret_const_0x13__08296bbc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return 19;
}
