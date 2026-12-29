/*
 * app_fn_08262A68 -- S865 stock function at 0x08262a68.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame record stores are dead
 * (never read back, no address escapes), so no frame is
 * retained. The return value is 0 on every path.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820bba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08262a68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_0820bba0(*(volatile uint16_t *)(uintptr_t)a0, a1, a2, a3);
    uint32_t val2 = (v == 0) ? 0x0000FFFFu
        : *(volatile uint16_t *)((uint8_t *)(uintptr_t)v + 16);
    (void)val2;
    ext_08309260(0x08338C18u, 0x060BF317u, 0x00000005u,
                 *(volatile uint16_t *)(uintptr_t)a0);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) =
        *(volatile uint32_t *)(uintptr_t)0x08329406u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 8) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)0x08329406u + 4);
    return 0;
}
