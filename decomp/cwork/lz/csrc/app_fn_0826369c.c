/*
 * app_fn_0826369C -- S865 stock function at 0x0826369c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block
 * by block. The render's frame record stores are dead
 * (never read back, no address escapes), so no frame is
 * retained. Every exit returns the last callee's result;
 * the flag-byte read on the equal path does not change
 * it.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824079c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08263658(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0826369c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t s = ext_08309260(0x08338C18u, 0x060BFFD3u, 0x00000002u, a0);
    if (*(volatile uint32_t *)(uintptr_t)0x142404B8u != a0)
        return s;
    *(volatile uint8_t *)(uintptr_t)0x142404AEu = (uint8_t)1u;
    uint32_t u = ext_0824079c(0u, 0x00000004u, 0x00000001u, 0x00000014u);
    if (*(volatile uint8_t *)(uintptr_t)0x142404AFu != 1u)
        return u;
    return ext_08263658(u, 0x00000004u, 0x00000001u, 0x00000014u);
}
