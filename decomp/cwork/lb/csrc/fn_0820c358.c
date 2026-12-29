/*
 * app_fn_0820C358 -- S865 stock function at 0x0820C358.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render builds its
 * argument block in its frame at offset 960 and passes
 * addresses inside it to three calls; the local array
 * below is the same construction (offsets from the array
 * base, zero-filled where the render's frame prelude
 * zeroes them). Proof is the fw-opt adjudication of this
 * source (see RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826f6b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820c358(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    uint8_t buf[24];
    for (volatile uint8_t *zp = buf; zp < buf + 24; zp++) *zp = 0;
    uint32_t bufaddr = (uint32_t)(uintptr_t)buf;
    buf[15] = (uint8_t)a1;
    ext_082665c0(bufaddr + 0x14u, 0u, 0x1Cu, a3);
    ext_08309260(0x08338924u, 0x06070B73u, 1u, a1 & 0xFFu);
    if (a0 == 0)
        return 0x03FFFFF1u;
    buf[18] = 0x1Bu;
    buf[19] = 0x33u;
    buf[20] = 0u;
    ext_08309de0(bufaddr + 0x15u, bufaddr + 0x0Fu, 1u, 0x33u);
    *(uint16_t *)(buf + 16) = 4u;
    uint32_t b = buf[15];
    *(uint32_t *)(buf + 0) = b;
    ext_08309260(0x08338924u, 0x06070BC6u, 2u, a0);
    return ext_0826f6b4(a0, bufaddr + 0x10u, 2u, a0);
}
