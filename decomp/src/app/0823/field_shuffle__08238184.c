/*
 *
 * Conversion proof (Task AE2, 2026-12-13): C-byte — byte-identical: clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tool: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-bulk.json.
 * field_shuffle__08238184 — S865 CM4 image, flash 0x08238184, 6 bytes, leaf.
 * GENERATED candidate (tools/gen_bulk.py) from the original:
 *   movs r0, #0
 *   str r0, [r1]
 *   bx lr
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>

void field_shuffle__08238184(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)((uint8_t *)a1 + 0) = 0;
}
