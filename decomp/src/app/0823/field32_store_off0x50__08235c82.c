/*
 *
 * Conversion proof (Task AE2, 2026-12-13): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tool: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-bulk.json.
 * field32_store_off0x50__08235c82 — S865 CM4 image, flash 0x08235C82, 4 bytes, leaf.
 * GENERATED candidate (tools/gen_bulk.py) from the original:
 *   str r1, [r0, #0x50]
 *   bx lr
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>

void field32_store_off0x50__08235c82(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)((uint8_t *)a0 + 80) = a1;
}
