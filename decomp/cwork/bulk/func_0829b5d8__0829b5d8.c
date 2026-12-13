/*
 * func_0829b5d8 — S865 CM4 image, flash 0x0829B5D8, 6 bytes, leaf.
 * GENERATED candidate (tools/gen_bulk.py) from the original:
 *   adds r0, #0xc
 *   uxth r0, r0
 *   bx lr
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>

uint32_t func_0829b5d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ((a0 + 12) & 0xffff);
}
