/*
 * claim_object_init_fields__082d17e0 -- S865 stock function at 0x082d17e0.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d1710(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083095b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t claim_object_init_fields__082d17e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t c1 = a1, c2 = a2;
    if (a0 == 0) {
        ext_08267dd4(0x0832E881u, 0x083306E3u, 0xC5u, a3);
        c1 = 0x083306E3u;
        c2 = 0xC5u;
    }
    uint32_t obj = ext_083095b0(0x14244C7Cu, c1, c2, a3);
    if (obj == 0)
        return 0;
    uint32_t flag = *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj + 8);
    if (flag != 0)
        ext_08267dd4(0x0832E881u, 0x083306E3u, 0xCAu, flag);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj + 8) = 1u;
    uint32_t h = ext_082d1710(obj, a1, c2, 1u);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 16) = a0;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)obj + 12) = (uint16_t)h;
    ext_081fd344(0u, 0x060CB0A1u, 3u, a0);
    return obj + 0xCu;
}
