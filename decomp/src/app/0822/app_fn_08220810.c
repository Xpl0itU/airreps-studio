/*
 * app_fn_08220810 -- S865 stock function at 0x08220810.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's loop runs four
 * times over the record at 0x142347A0 (stepping it by 12
 * bytes per pass through its frame block, offsets from
 * the array base below, the render's frame + 952) and the
 * exit paths converge on the final call with the argument
 * registers each arm leaves behind, tracked explicitly
 * (x3: the fourth argument register, which each pass
 * leaves holding that pass's index).
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821eb68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ec18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ec48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082207cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e90(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08220810(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    ext_0821ec18(a0, a1, a2, a3);
    ext_08309260(0x08338C88u, 0x06083EAEu, 0u, a3);
    uint32_t saved = ext_08309830(0x3E8u, 0x06083EAEu, 0u, a3);
    if (saved == 0) {
        uint32_t v = ext_08309260(0x08338C88u, 0x06083EECu, 0u, a3);
        return ext_0821ec48(v, 0x06083EECu, 0u, a3);
    }
    uint8_t buf[40];
    for (volatile uint8_t *zp = buf; zp < buf + 40; zp++) *zp = 0;
    uint32_t bufaddr = (uint32_t)(uintptr_t)buf;
    uint32_t base = 0x142347A0u;
    uint32_t i = 0;
    uint32_t x3 = a3;
    for (;;) {
        if (i == 4u) {
            ext_082665c0(0x1423479Cu, 0u, i, x3);
            *(uint32_t *)(buf + 28) = 0u;
            *(uint32_t *)(buf + 36) = 0u;
            *(uint16_t *)(buf + 28) = 0x101u;
            *(uint32_t *)(buf + 32) = 0x1864u;
            uint32_t v = ext_0821eb68(0xEu, bufaddr + 28u, 0x1423479Cu, i);
            v = ext_08309e90(saved, bufaddr + 28u, 0x1423479Cu, i);
            return ext_0821ec48(v, bufaddr + 28u, 0x1423479Cu, i);
        }
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 6) = (uint8_t)i;
        uint32_t v = ext_082207cc(base, saved, 0x3E8u, x3);
        if (v != 0)
            ext_08309260(0x08338C88u, 0x06083F35u, 1u, i);
        else
            ext_0820c1e6(base, saved, 6u, x3);
        *(uint32_t *)(buf + 20)
            = *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 5);
        *(uint32_t *)(buf + 16)
            = *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 4);
        *(uint32_t *)(buf + 12)
            = *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 3);
        *(uint32_t *)(buf + 8)
            = *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 2);
        *(uint32_t *)(buf + 4)
            = *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 1);
        *(uint32_t *)(buf + 0)
            = *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 0);
        base += 12u;
        ext_08309260(0x08338C88u, 0x06083F35u + 0x5Du, 7u, i);
        x3 = i;
        i += 1u;
    }
}
