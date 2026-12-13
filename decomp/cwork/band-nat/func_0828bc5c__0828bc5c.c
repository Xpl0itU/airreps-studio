/*
 * func_0828bc5c — S865 CM4 image, flash 0x0828BC5C, 32 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x0828bc5c  movs r3, #0
 *   0x0828bc5e  movs r2, #1
 *   0x0828bc60  strb.w r3, [r0, #0x58]
 *   0x0828bc64  strh.w r3, [r0, #0x56]
 *   0x0828bc68  str r3, [r0, #0x38]
 *   0x0828bc6a  strb.w r3, [r0, #0x64]
 *   0x0828bc6e  ldr r3, [pc, #0xc]
 *   0x0828bc70  strh.w r2, [r0, #0x52]
 *   0x0828bc74  strb.w r2, [r0, #0x5a]
 *   0x0828bc78  str r3, [r0, #0x40]
 *   0x0828bc7a  bx lr
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_0828bc5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 88)) = (uint8_t)0x00000000u;
    *(uint16_t *)(((uint8_t *)(uintptr_t)a0 + 86)) = (uint16_t)0x00000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)a0 + 56)) = (uint32_t)0x00000000u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 100)) = (uint8_t)0x00000000u;
    *(uint16_t *)(((uint8_t *)(uintptr_t)a0 + 82)) = (uint16_t)0x00000001u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)a0 + 90)) = (uint8_t)0x00000001u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)a0 + 64)) = (uint32_t)0x0828A2C9u;
    return a0;
}
