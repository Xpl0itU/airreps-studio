/*
 * app_fn_0825E8FC -- S865 stock function at 0x0825e8fc.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The null path is the
 * render's tail call. On the main path both exits return
 * the byte at base + 15, as rendered (the == 2 test only
 * selects between two identical return blocks).
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825b088(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825e1dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0825e8fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    if (a0 == 0)
        return ext_08309260(0x08339008u, 0x060BA07Fu, 0u, a3);
    uint32_t b = *(volatile uint8_t *)(uintptr_t)a0;
    uint32_t t = ext_08309260(0x08339008u, 0x060BA0CFu, 1u, b);
    b = *(volatile uint8_t *)(uintptr_t)a0;
    uint32_t base = *(volatile uint32_t *)(uintptr_t)0x1423B38Cu;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 50) = (uint8_t)b;
    ext_0825b088(t, 0x060BA0CFu, b, base);
    base = *(volatile uint32_t *)(uintptr_t)0x1423B38Cu;
    uint32_t sel = *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 15);
    if (sel == 2u)
        return ext_0825e1dc(sel, 0x060BA0CFu, b, base);
    return sel;
}
