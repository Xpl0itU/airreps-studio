/*
 * app_fn_0830816A -- S865 stock function at 0x0830816a.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping and
 * the IT-block scaffolding transcribed to the plain
 * conditionals they evaluate to; behaviour transcribed
 * block by block. The render's frame spill slots are dead
 * (their restores are never used), so no frame is
 * retained. The trailing callee's fourth argument is
 * path-dependent (the entry a3, or the shifted mask word
 * on the two computed paths) and is tracked in v3.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083056c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309010(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083090f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309fc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0830816a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t obj = a1;
    uint32_t cur = *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 8);
    uint32_t sel;
    uint32_t v3 = a3;
    if (cur > a3) {
        sel = a3;
    } else {
        sel = cur;
        uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)obj + 12);
        if ((h & 0x00000480u) != 0) {
            uint32_t base0 = *(volatile uint32_t *)(uintptr_t)obj;
            uint32_t v1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 16);
            uint32_t diff = base0 - v1;
            uint32_t t5 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 20);
            t5 = t5 + (t5 << 1);
            t5 = t5 + (t5 >> 31);
            uint32_t cand = (a3 + 1u) + diff;
            uint32_t q = (uint32_t)((int32_t)t5 >> 1);
            if (q < cand)
                q = cand;
            uint32_t sh = h << 0x00000015u;
            v3 = sh;
            uint32_t v;
            if ((int32_t)sh < 0) {
                v = ext_08309010(a0, q, h, sh);
                if (v == 0) {
                    *(volatile uint32_t *)(uintptr_t)a0 = 0x0000000Cu;
                    *(volatile uint16_t *)((uint8_t *)(uintptr_t)obj + 12) =
                        (uint16_t)(*(volatile uint16_t *)((uint8_t *)(uintptr_t)obj + 12)
                                   | 0x00000040u);
                    return 0xFFFFFFFFu;
                }
                ext_08309de0(v,
                    *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 16),
                    diff, sh);
            } else {
                v = ext_08309fc0(a0, v1, q, sh);
                if (v == 0) {
                    ext_083090f0(a0,
                        *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 16),
                        q, sh);
                    *(volatile uint32_t *)(uintptr_t)a0 = 0x0000000Cu;
                    *(volatile uint16_t *)((uint8_t *)(uintptr_t)obj + 12) =
                        (uint16_t)(*(volatile uint16_t *)((uint8_t *)(uintptr_t)obj + 12)
                                   | 0x00000040u);
                    return 0xFFFFFFFFu;
                }
            }
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 16) = v;
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 20) = q;
            *(volatile uint32_t *)(uintptr_t)obj = v + diff;
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 8) = q - diff;
            sel = a3;
        }
    }
    ext_083056c4(*(volatile uint32_t *)(uintptr_t)obj, a2, sel, v3);
    uint32_t n = *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 8);
    uint32_t o = *(volatile uint32_t *)(uintptr_t)obj;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 8) = n - sel;
    *(volatile uint32_t *)(uintptr_t)obj = o + sel;
    return 0;
}
