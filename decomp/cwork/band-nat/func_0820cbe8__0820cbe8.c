/*
 * func_0820cbe8 — S865 CM4 image, flash 0x0820CBE8, 32 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend:
 * natural-expression translation) from the original:
 *   0x0820cbe8  ldr r3, [pc, #0x1c]
 *   0x0820cbea  mov.w r2, #0x1f4
 *   0x0820cbee  str r2, [r3]
 *   0x0820cbf0  ldr r2, [pc, #0x18]
 *   0x0820cbf2  movs r3, #0
 *   0x0820cbf4  str r3, [r2]
 *   0x0820cbf6  ldr r2, [pc, #0x18]
 *   0x0820cbf8  strb r3, [r2]
 *   0x0820cbfa  ldr r2, [pc, #0x18]
 *   0x0820cbfc  str r3, [r2]
 *   0x0820cbfe  ldr r2, [pc, #0x18]
 *   0x0820cc00  str r3, [r2]
 *   0x0820cc02  ldr r2, [pc, #0x18]
 *   0x0820cc04  str r3, [r2]
 *   0x0820cc06  bx lr
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_0820cbe8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)(((uint8_t *)(uintptr_t)0x14207318u)) = (uint32_t)0x000001F4u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0x14232CD8u)) = (uint32_t)0x00000000u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)0x14232CF4u)) = (uint8_t)0x00000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0x14232CF0u)) = (uint32_t)0x00000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0x14232CF8u)) = (uint32_t)0x00000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0x14232CE4u)) = (uint32_t)0x00000000u;
    return a0;
}
