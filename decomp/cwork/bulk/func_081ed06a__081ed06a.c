/*
 * func_081ed06a — S865 CM4 image, flash 0x081ED06A, 6 bytes, leaf.
 * GENERATED candidate (tools/gen_bulk.py) from the original:
 *   cbz r0, #0x81ed06e
 *   subs r0, #0xc
 *   bx lr
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>

uint32_t func_081ed06a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return a0;
    }
    return (a0 - 12);
}
