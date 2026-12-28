/*
 * app_fn_081E9A28 -- S865 stock function at 0x081e9a28.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame held only dead
 * callee-save spills, so it is dropped. After an
 * ext_082832d0 call, a countdown from the ext_081e998a
 * result drives the loop: each round resolves a node
 * through ext_081e99dc from the head word at 0x142304B4,
 * feeds its word/halfword pair to ext_081e9998, and calls
 * ext_08294340 when either is non-zero; the last call
 * result is returned. Parameters pass through, so
 * a0..a3 stay neutral (4 neutral parameters).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e998a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e9998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e99dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08294340(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e9a28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    ext_082832d0(a0, a1, a2, a3);
    uint32_t count = ext_081e998a(*(volatile uint32_t *)(0x142304B4u), a1, a2, a3);
    uint32_t r = 0;
    while (count != 0) {
        uint32_t node = ext_081e99dc(*(volatile uint32_t *)(0x142304B4u), count, a2, a3);
        uint32_t w = *(volatile uint32_t *)(uintptr_t)node;
        uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)node + 4);
        r = ext_081e9998(*(volatile uint32_t *)(0x142304B4u), w, h, a3);
        if (w != 0 || h != 0)
            r = ext_08294340(w, w, h, a3);
        count -= 1;
    }
    return r;
}
