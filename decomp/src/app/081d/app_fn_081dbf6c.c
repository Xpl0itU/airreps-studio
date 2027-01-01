/*
 * app_fn_081DBF6C -- S865 stock function at 0x081dbf6c.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The tail bit test is the
 * render's sh_lsl(flag, 31) sign, i.e. flag & 1. The dead
 * shift on the last exit is noted, not reproduced as a
 * value.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081dbaa0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081db8ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081db9f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dba0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081dbf6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1;
    const uint32_t G = 0x1420A6B4u;
    ext_081dba0c(1u, 0u, a2, a3);
    uint32_t b16 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 16);
    ext_081db8ac(0u, b16, a2, G);
    ext_081dba0c(1u, 1u, a2, G);
    ext_081db9f0(1u, 1u, a2, G);
    uint32_t t = ext_08309260(0x08338DBCu, 0x0600F156u, 0u, G);
    uint32_t flag = *(volatile uint8_t *)(uintptr_t)0x1420A7DBu;
    if ((flag & 1u) == 0)
        return t;
    uint32_t v = *(volatile uint8_t *)(uintptr_t)0x1420A39Du;
    if (v == 0) {
        /* OC Phase 1 (NX R1 F5): stock loads the byte at
         * 0x1420A7DB + 1, shifts it left 15 and tail-calls
         * 0x081dbaa0 with (0, byte << 15, 0x1420A39D, entry
         * a3 restored by the epilogue pop); restore it. */
        uint32_t nb = *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x1420A7DBu + 1);
        return ext_081dbaa0(0u, nb << 15, 0x1420A39Du, a3);
    }
    uint32_t base = *(volatile uint32_t *)(uintptr_t)0x14206D88u;
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 76);
    uint32_t out = w | (v << 20);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 76) = out;
    return out;
}
