/*
 * app_fn_082A2698 -- S865 stock function at 0x082a2698.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082a2698(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t base = a0 + *(volatile uint16_t *)(uintptr_t)a0;
    uint32_t code = *(volatile uint16_t *)((uint8_t *)(uintptr_t)base + 4);
    int match = code == 0x206Eu || code == 0xFE05u || code == 0x206Fu
             || code == 0xFE06u || code == 0xFE38u || code == 0xFE39u;
    if (!match) {
        ext_08309150(a0, a1, 0xFE39u, code);
        return 0u;
    }
    uint32_t v = ext_082abdb2(code, 3u, code, code);
    if (v == 0) return 1u;
    uint32_t dst = v + *(volatile uint16_t *)(uintptr_t)v;
    uint32_t b6 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 6);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 5) = (uint8_t)b6;
    uint32_t h2 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)base + 2);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 6) = (uint16_t)h2;
    ext_08309150(a0, 3u, h2, dst);
    ext_082abc2c(v, 3u, h2, dst);
    return 0u;
}
