/*
 * app_fn_082A0D20 -- S865 stock function at 0x082a0d20.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The render's frame slot at +1004 is a plain local
 * cell: it is written before each ext_082d2fdc call
 * and reloaded after, and no pointer to it escapes,
 * so it is modelled as a local.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb9d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2fdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082a0d20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t p = a0 + *(volatile uint16_t *)(uintptr_t)a0;
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p - 3);
    uint32_t v = ext_082d0ab0(b, a1, a2, p);
    uint32_t cell = v + 0x2B0u;
    uint32_t t = ext_082d2fdc(0x1Bu, cell, a2, a3);
    if (t == 0) t = ext_082d2fdc(0x32u, cell, a2, a3);
    if (t == 0) t = ext_082d2fdc(0x47u, cell, a2, a3);
    if (t == 0) t = ext_082d2fdc(0x46u, cell, a2, a3);
    if (t != 0) {
        ext_08309150(a0, cell, a2, a3);
        return 0;
    }
    uint32_t flag = *(volatile uint8_t *)(uintptr_t)(0x14242DCCu + 131u);
    if (flag == 1u) {
        ext_081fd344(t, 0x060C46AEu, t, flag);
        return 5;
    }
    uint32_t b4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 4);
    ext_081fd344(t, 0x060C4717u, 1u, b4);
    ext_082bb9d0(v, 0x060C4717u, 1u, b4);
    ext_082d0d90(v, 0x32u, a0, b4);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 594) = 1u;
    return t;
}
