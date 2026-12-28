/*
 * app_fn_0823CCE8 -- S865 stock function at 0x0823cce8.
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

uint32_t ext_081d0efe(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d0f02(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e0f0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823cc20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823cce8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    uint32_t v = *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x14239D1C + 35);
    if (v == 5) {
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x14239D1C + 32) = 7u;
        return v;
    }
    if (v == 0x14u) {
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x14239D1C + 35) = 0x15u;
        uint32_t w = *(volatile uint32_t *)(uintptr_t)0x14239E44;
        ext_08309850(w, 8u, 0u, 0u);
        uint32_t b = *(volatile uint8_t *)(uintptr_t)0x14239D18;
        uint32_t mid = ext_081e0f0c(b, 8u, 0u, 0x14239D18u);
        uint32_t t = ext_08309260(0x08339238u, 0x0609D4FCu, 1u, mid);
        uint32_t u = ext_081d0f02(t, 0x0609D4FCu, 1u, mid);
        uint32_t x = ext_081d0efe(u, u, 1u, mid);
        return ext_0823cc20(8u, u, x, mid);
    }
    if (v == 3)
        return v;
    return ext_08309260(0x08339238u, 0x0609D53Bu, 1u, v);
}
