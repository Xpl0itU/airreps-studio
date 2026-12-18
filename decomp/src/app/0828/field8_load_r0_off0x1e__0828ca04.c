/*
 *
 * Conversion proof (Task AE2, 2026-12-13): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tool: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-bulk.json.
 * field8_load_r0_off0x1e__0828ca04 — S865 CM4 image, flash 0x0828CA04, 4 bytes, leaf.
 * GENERATED candidate (tools/gen_bulk.py) from the original:
 *   ldrb r0, [r0, #0x1e]
 *   bx lr
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>

uint32_t field8_load_r0_off0x1e__0828ca04(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return *(uint8_t *)((uint8_t *)a0 + 30);
}
