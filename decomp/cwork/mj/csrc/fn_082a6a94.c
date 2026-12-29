/*
 * app_fn_082A6A94 -- S865 stock function at 0x082a6a94.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead (their
 * restores are never used), so no frame is retained. The
 * two trailing callees receive the same argument
 * registers: the entry a0 (first callee) / the first
 * callee-chain value v (second), then the two bytes last
 * loaded from the constant record, then the header
 * pointer p.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082a6a94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    uint32_t v = ext_082abdb2(0x1005u, 0x00000008u, a2, a3);
    if (v == 0)
        return 1;
    uint32_t p = v + *(volatile uint16_t *)(uintptr_t)v;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 6) = (uint8_t)~0x00000023u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 7) = (uint8_t)0x00000005u;
    uint32_t src = 0x0832E936u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 8) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 5);
    uint32_t b6 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 6);
    uint32_t b4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 4);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 9) = (uint16_t)b6;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 11) = (uint16_t)b4;
    ext_08309150(a0, b6, b4, p);
    ext_082abc2c(v, b6, b4, p);
    return 0;
}
