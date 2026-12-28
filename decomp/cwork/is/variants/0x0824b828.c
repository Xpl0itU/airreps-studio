/*
 * nvkey_f082_write_0x55__0824b828 -- S865 stock function at 0x0824B828.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render stores the
 * argument words in its frame at offset 1008 and writes
 * the byte 0x55 over the top byte of the saved a2 word;
 * the second call receives that byte's address. The local
 * array below is the same construction (offsets from the
 * array base). Proof is the fw-opt adjudication of this
 * source (see RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e640c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t nvkey_f082_write_0x55__0824b828(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    ext_08309260(0x08339008u, 0x060A65C7u, 1u, a0);
    uint8_t abuf[16];
    for (volatile uint8_t *zp = abuf; zp < abuf + 16; zp++) *zp = 0;
    *(uint32_t *)(abuf + 0) = a0;
    *(uint32_t *)(abuf + 4) = a1;
    *(uint32_t *)(abuf + 8) = a2;
    abuf[7] = 0x55u;
    uint32_t abufaddr = (uint32_t)(uintptr_t)abuf;
    return ext_081e640c(0xF082u, abufaddr + 7u, 1u, 0x55u);
}
