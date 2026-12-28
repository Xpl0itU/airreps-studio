/*
 * app_fn_082B47FC -- S865 stock function at 0x082b47fc.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame held only dead
 * callee-save spills, so it is dropped. A node is allocated
 * through ext_082abf16 (0x22, 9, a2, a3); on failure the
 * function returns 1. Otherwise a zero byte is stamped at
 * node + len + 3, ext_08309de0 copies 0x20 bytes from the
 * record sum + 1 to node + len + 4, ext_082abc2c finishes
 * and 0 is returned. a2/a3 pass through to the allocator
 * only and stay neutral (2 neutral parameters).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abf16(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082b47fc(uint32_t rec, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    uint32_t node = ext_082abf16(0x22u, 9, a2, a3);
    if (node == 0)
        return 1;
    uint32_t sum = *(volatile uint16_t *)(uintptr_t)rec + rec;
    uint32_t len = *(volatile uint16_t *)(uintptr_t)node;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)(len + node + 2) + 1) = 0;
    ext_08309de0(len + node + 4, sum + 1, 0x20u, node + 2);
    ext_082abc2c(node, sum + 1, 0x20u, node + 2);
    return 0;
}
