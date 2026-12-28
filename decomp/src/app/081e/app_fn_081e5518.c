/*
 * app_fn_081E5518 -- S865 stock function at 0x081e5518.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame held only dead
 * callee-save spills, so it is dropped. A value above 11
 * first runs the ext_08267e20 notice call; the value is
 * then logged through ext_08309260, stored at 0x04024650
 * and returned. a1..a3 are unused and stay neutral
 * (3 neutral parameters).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e5518(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    if (value > 11)
        ext_08267e20(0x0601A827u + 0x48u, 0x0601A827u, 0x1EAu, 0x3DDu);
    ext_08309260(0x0833928Cu, 0x0601A871u, 1, value);
    *(volatile uint32_t *)(0x04024650u) = value;
    return value;
}
