/*
 * func_0828ca04 — S865 CM4 image, flash 0x0828CA04, 4 bytes, leaf.
 * GENERATED candidate (tools/gen_bulk.py) from the original:
 *   ldrb r0, [r0, #0x1e]
 *   bx lr
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>

uint32_t func_0828ca04(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return *(uint8_t *)((uint8_t *)a0 + 30);
}
