/*
 * app_fn_082BE1CC -- S865 stock function at 0x082be1cc.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame held only dead
 * callee-save spills, so it is dropped. A node is allocated
 * through ext_082abd14 (6, 0xF5, a2, a3); on failure 0 is
 * returned. Otherwise ext_08309de0 copies 6 bytes from
 * node + length + 2 to rec + 2 and the node is returned.
 * a1 is unused and a2/a3 pass through to the allocator,
 * so they stay neutral (3 neutral parameters).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082abd14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082be1cc(uint32_t rec, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    uint32_t node = ext_082abd14(6, 0xF5u, a2, a3);
    if (node == 0)
        return 0;
    uint32_t len = *(volatile uint16_t *)(uintptr_t)node;
    ext_08309de0(len + node + 2, rec + 2, 6, len + node);
    return node;
}
