/*
 * app_fn_082E6484 -- S865 stock function at 0x082e6484.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render has no frame use beyond the
 * standard prologue. The low bit of the value is fanned
 * out into three flag bytes of the record at 0x142423D0
 * (bit 2 at +2, bit 1 at +1, bit 2 at +7) and 2 is
 * returned. a1..a3 are unused and stay neutral
 * (3 neutral parameters).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e6484(uint32_t value, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint8_t *rec = (uint8_t *)(uintptr_t)0x142423D0u;
    uint32_t bit = value & 1u;
    rec[2] = (uint8_t)((rec[2] & ~4u) | ((bit << 2) & 4u));
    rec[1] = (uint8_t)((rec[1] & ~2u) | ((bit << 1) & 2u));
    rec[7] = (uint8_t)((rec[7] & ~4u) | ((bit << 2) & 4u));
    return 2;
}
