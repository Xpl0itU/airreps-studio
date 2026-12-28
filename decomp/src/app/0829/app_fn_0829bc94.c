/*
 * app_fn_0829BC94 -- S865 stock function at 0x0829bc94.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame held only dead
 * callee-save spills, so it is dropped. A node is allocated
 * through ext_0829b5b2 (a0, 0, 3, a3); on failure 0 is
 * returned. Otherwise the tag byte 0x1B and the a1/a2 bytes
 * are appended at node + length, ext_082d11a0 finalises,
 * and 0 is returned.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0829b5b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0829bc94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t node = ext_0829b5b2(a0, 0, 3, a3);
    if (node == 0)
        return 0;
    uint32_t len = *(volatile uint16_t *)(uintptr_t)node;
    uint8_t *tail = (uint8_t *)(uintptr_t)(node + len);
    *tail = 0x1B;
    *(volatile uint8_t *)(tail + 1) = (uint8_t)a1;
    *(volatile uint8_t *)(tail + 2) = (uint8_t)a2;
    ext_082d11a0(node, 0, len, node + len);
    return 0;
}
