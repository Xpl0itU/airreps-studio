/*
 * app_fn_081DE474 -- S865 stock function at 0x081de474.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The argument registers are tracked explicitly (r1v/r2v)
 * where the guarded log call overwrites them.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de118(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081de258(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081de27c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308fc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081de474(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1;
    const uint32_t b = 0xA2080000u;
    uint32_t *reg52 = (uint32_t *)(uintptr_t)(b + 52u);
    uint32_t *reg136 = (uint32_t *)(uintptr_t)(b + 136u);
    uint32_t v = ext_081de258(0u, 0x101u, a2, a3);
    v = ext_081de258(2u, 0x103u, a2, a3);
    *reg52 = 0x100u;
    v = ext_081de118(v, 0x103u, a2, 0x100u);
    *reg52 = 0x101u;
    v = ext_081de118(v, 0x103u, a2, 0x101u);
    v = ext_081de27c(1u, 0x103u, a2, 0x101u);
    uint32_t r1v = v | 0x80u;
    uint32_t r2v = a2;
    v = ext_081de258(1u, r1v, r2v, 0x101u);
    uint32_t w = *reg52 | 2u;
    *reg52 = w;
    v = ext_081de118(v, r1v, r2v, w);
    w = *reg52 | 6u;
    *reg52 = w;
    v = ext_081de118(v, r1v, r2v, w);
    v = ext_08308fc0(0x3E8u, r1v, r2v, w);
    w = *reg52 & ~4u;
    *reg52 = w;
    v = ext_081de118(v, r1v, r2v, w);
    w = *reg52 | 2u;
    *reg52 = w;
    v = ext_081de118(v, r1v, r2v, w);
    if (w & 1u) {
        v = ext_08309e10(0x08339318u, 0x06011182u, 1u, *reg52);
        r1v = 0x06011182u;
        r2v = 1u;
    }
    *reg136 = 0x101u;
    v = ext_081de118(v, r1v, r2v, 0x101u);
    *reg136 = 0x201u;
    v = ext_081de118(v, r1v, r2v, 0x201u);
    v = ext_08308fc0(0xC8u, r1v, r2v, 0x201u);
    uint32_t w116 = *(volatile uint32_t *)(uintptr_t)(b + 116u) & 0x600u;
    if (w116 == 0x600u) return v;
    return ext_08309e10(0x08339318u, 0x060111CDu, 1u,
                        *(volatile uint32_t *)(uintptr_t)(b + 116u));
}
