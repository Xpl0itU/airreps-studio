/*
 * func_08235c7e — S865 CM4 image, flash 0x08235C7E, 4 bytes, leaf.
 * GENERATED candidate (tools/gen_bulk.py) from the original:
 *   str r1, [r0, #0x4c]
 *   bx lr
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>

void func_08235c7e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)((uint8_t *)a0 + 76) = a1;
}
