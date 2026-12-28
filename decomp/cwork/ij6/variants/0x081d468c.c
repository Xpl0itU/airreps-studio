/*
 * app_fn_081D468C -- S865 stock function at 0x081d468c.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame held only dead
 * argument spills (the masked a0 store is never re-read),
 * so it is dropped. Four halfwords from the table at
 * 0x14209F26 feed ext_081d4c04 in rendered register
 * order; the result is kept only when its 0x8000 bit is
 * clear, then logged through ext_08309260 and returned.
 * All parameters are unused, so a0..a3 stay neutral
 * (4 neutral parameters).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d4c04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d468c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    const uint8_t *tab = (const uint8_t *)(uintptr_t)0x14209F26u;
    uint32_t r = ext_081d4c04(*(volatile const uint16_t *)(tab + 2),
                              *(volatile const uint16_t *)(tab + 0),
                              *(volatile const uint16_t *)(tab + 6),
                              *(volatile const uint16_t *)(tab + 4));
    uint32_t sel = ((r & 0x8000u) == 0) ? r : 0;
    ext_08309260(0x08339318u, 0x06007EB4u, 1, sel);
    return sel;
}
