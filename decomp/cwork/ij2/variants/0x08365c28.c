/*
 * app_fn_08365C28 -- S865 stock function at 0x08365c28.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08365c28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t hi = *(volatile uint8_t *)(uintptr_t)0x14208924u;
    uint32_t div = *(volatile uint8_t *)(uintptr_t)0x1420891Du;
    uint32_t q = (div == 0) ? 0u
        : (uint32_t)((int32_t)a0 / (int32_t)div);
    q &= 0xFFu;
    if (q >= hi) q = hi;
    uint32_t mode = *(volatile uint8_t *)(uintptr_t)0x14245EE4u;
    if (mode != 0) {
        uint32_t sub = *(volatile uint8_t *)(uintptr_t)(0x14245EE4u + 1u);
        if (sub == 2u && div > 1u) {
            uint32_t t = *(volatile uint8_t *)(uintptr_t)0x14208925u >> 2;
            uint32_t q2 = (t == 0) ? 0u
                : (uint32_t)((int32_t)a0 / (int32_t)t);
            q = q2 & 0xFFu;
        }
    }
    int32_t idx = (int32_t)(q << 16) >> 16;
    uint32_t tbl = *(volatile uint32_t *)(uintptr_t)0x14241D8Cu;
    uint32_t dst = *(volatile uint32_t *)(uintptr_t)0x14208948u;
    uint32_t val = *(volatile uint16_t *)(
        (uint8_t *)(uintptr_t)tbl + (idx << 1));
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 20) = (uint16_t)val;
    uint32_t byte;
    if (mode == 0) {
        uint32_t p2 = *(volatile uint32_t *)(uintptr_t)0x14241DC8u;
        uint32_t b2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p2 + q);
        byte = (uint8_t)((b2 << 1) | ~0x5Eu);
    } else {
        uint32_t sub2 = *(volatile uint8_t *)(uintptr_t)(0x14245EE4u + 1u);
        if (sub2 > 1u) {
            if (sub2 != 2u) {
                uint32_t p2 = *(volatile uint32_t *)(uintptr_t)0x14241DC8u;
                uint32_t b2 = *(volatile uint8_t *)(
                    (uint8_t *)(uintptr_t)p2 + q);
                byte = (uint8_t)((b2 << 1) | ~0x5Eu);
            } else {
                byte = 0xE1u;
            }
        } else {
            byte = 0xF7u;
        }
    }
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 36) = (uint8_t)byte;
    uint32_t base2 = *(volatile uint32_t *)(uintptr_t)0x14241D50u;
    uint32_t lo = *(volatile uint16_t *)(
        (uint8_t *)(uintptr_t)base2 + (idx << 1));
    uint32_t hi2 = *(volatile uint16_t *)(
        (uint8_t *)(uintptr_t)base2 + (idx << 1));
    *(volatile uint32_t *)(uintptr_t)0xB1000034u
        = (lo & 0xFFFFu) | (hi2 << 16);
    int set = (a1 == 8u) || (a1 > 6u && (a1 & 1u));
    uint32_t w = *(volatile uint32_t *)(uintptr_t)0xB1000000u;
    if (set) {
        *(volatile uint32_t *)(uintptr_t)0xB1000000u = w | 0x30u;
    } else {
        *(volatile uint32_t *)(uintptr_t)0xB1000000u
            = (w & ~0x30u) | 0x20u;
    }
    return (uint32_t)idx;
}
