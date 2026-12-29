/*
 * app_fn_08361334 -- S865 stock function at 0x08361334.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The render's frame store/reload of the
 * ext_0835e6f4 argument pointer only restates a
 * local value; it is modelled as a local.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835e6c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e6f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e764(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366848(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08361334(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    uint32_t t = ext_0835e764(a0 + 0xA8u, a0 + 0x88u, a2, a3);
    uint32_t adj = (t > 0x1388u) ? 0x10u : 0x08u;
    uint32_t prod = t * (*(volatile uint8_t *)(
        (uint8_t *)(uintptr_t)a0 + 202) + 0xFAu);
    uint32_t sum = prod / 0xF4240u
        + *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 200) + adj;
    uint32_t fld = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 124);
    uint32_t half = fld >> 1;
    if (fld <= 0x15u)
        ext_08366848(0x0832E881u, 0x08331573u, 0xBCu, fld);
    if (sum > half) sum = half;
    uint32_t argp = a0 + 0x90u;
    ext_0835e6f4(sum, argp, a0 + 0x88u, fld);
    uint32_t ret = ext_0835e6c4(0x0Fu, argp, a0 + 0x98u, fld);
    uint32_t p = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 212);
    uint32_t bit = (*(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 8) >> 1)
        & 1u;
    uint32_t tot = (uint32_t)((int32_t)0x40 >> bit) + (sum << 1);
    uint32_t quot = tot / 0x4E2u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 184) = quot << 2;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 188)
        = (uint16_t)((tot - 0x4E2u * quot) << 1);
    return ret;
}
