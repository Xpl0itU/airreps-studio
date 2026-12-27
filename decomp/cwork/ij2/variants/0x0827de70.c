/*
 * app_fn_0827DE70 -- S865 stock function at 0x0827de70.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The fourth argument of the final call is whatever the
 * three guarded blocks last left in r3; it is tracked
 * explicitly (r3v).
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827cfdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827d050(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827de4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0827de70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    ext_0827cfdc(a0, a1, a2, a3);
    ext_0827d050(a0, a1, a2, a3);
    ext_0827de4c(a0 + 0x24u, 0u, a2, a3);
    ext_0827de4c(a0 + 0x28u, 0u, a2, a3);
    ext_0827de4c(a0 + 0x2Cu, 1u, a2, a3);
    ext_0827de4c(a0 + 0x30u, 1u, a2, a3);
    uint32_t r3v = a3;
    uint32_t w60 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 60);
    if (w60 != 0) {
        ext_082824b0(1u, w60 - 0x1Cu, 0x0832CD8Eu, 0x65Bu);
        r3v = 0x65Bu;
    }
    uint32_t w52 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 52);
    if (w52 != 0) {
        ext_082824b0(0u, w52 - 0x1Cu, 0x0832CD8Eu, 0x65Fu);
        r3v = 0x65Fu;
    }
    uint32_t w56 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 56);
    if (w56 != 0) {
        ext_082824b0(0u, w56 - 0x1Cu, 0x0832CD8Eu, 0x663u);
        r3v = 0x663u;
    }
    uint32_t v = ext_082665c0(a0 + 0x24u, 0u, 0x38u, r3v);
    uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 20);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 20)
        = (uint16_t)(h & ~0x4000u);
    return v;
}
