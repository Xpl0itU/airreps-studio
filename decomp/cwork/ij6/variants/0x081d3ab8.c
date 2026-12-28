/*
 * app_fn_081D3AB8 -- S865 stock function at 0x081d3ab8.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame held only dead
 * callee-save spills, so it is dropped. The byte at
 * 0x14209B0A gates everything: clear returns a0 at once,
 * a set byte at +1 returns the constant 0x08339318, and
 * both clear runs the ext_081d38b0 / ext_081d39b0 /
 * ext_081d3a1c chain and returns its result. Parameters
 * pass through or are unused, so a0..a3 stay neutral
 * (4 neutral parameters).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d38b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d39b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d3a1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d3ab8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t b0 = *(volatile uint8_t *)(0x14209B0Au);
    if (b0 == 0)
        return a0;
    uint32_t b1 = *(volatile uint8_t *)(0x14209B0Au + 1);
    if (b1 != 0)
        return 0x08339318u;
    uint32_t r = ext_081d38b0(a0, a1, b0, b1);
    r = ext_081d39b0(r, a1, b0, b1);
    r = ext_081d3a1c(r, a1, b0, b1);
    return r;
}
