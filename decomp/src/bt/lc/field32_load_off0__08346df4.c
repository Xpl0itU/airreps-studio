/*
 *
 * Conversion proof (Task AE2, 2026-12-13): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tool: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-bulk.json.
 * field32_load_off0__08346df4 — S865 CM4 image, flash 0x08346DF4, 8 bytes, leaf.
 * GENERATED candidate (tools/gen_bulk.py) from the original:
 *   cbz r0, #0x8346dfa
 *   ldr r0, [r0, #-0xc]
 *   bx lr
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>

uint32_t field32_load_off0__08346df4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return a0;
    }
    return *(uint32_t *)((uint8_t *)a0 + -12);
}
