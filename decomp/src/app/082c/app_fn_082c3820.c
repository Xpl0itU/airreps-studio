/*
 * app_fn_082C3820 -- S865 stock function at 0x082C3820.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render passes three
 * addresses inside its frame block at offset 920 to the
 * calls; the local array below is the same construction
 * (offsets from the array base). Proof is the fw-opt
 * adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd240(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c376c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082c3820(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    uint8_t fbuf[96];
    for (volatile uint8_t *zp = fbuf; zp < fbuf + 96; zp++) *zp = 0;
    uint32_t fbufaddr = (uint32_t)(uintptr_t)fbuf;
    ext_082c376c(fbufaddr + 0x20u, a0 + 0xE4u, 0x20u, a3);
    ext_082c376c(fbufaddr + 0x40u, a0 + 0x104u, 0x20u, a3);
    uint32_t w = *(volatile uint32_t *)(uintptr_t)0x14242EE8u;
    ext_081fd240(fbufaddr + 0x20u, w, fbufaddr, 0x14242EE8u);
    return ext_082c376c(a0 + 0x124u, fbufaddr, 0x20u, 0x14242EE8u);
}
