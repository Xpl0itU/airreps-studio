/*
 * app_fn_08355214 -- S865 stock function at 0x08355214.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. Both early exits take the same
 * alternate path with the tested halfword as the callee's
 * fourth argument.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835e5b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ec28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08365b34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08355214(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t mmio = 0xB0010000u;
    uint32_t misc = 0x0402445Cu;
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)mmio + 436);
    uint32_t f = *(volatile uint32_t *)((uint8_t *)(uintptr_t)misc + 32);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)mmio + 436) =
        (w & ~0x0FFF0000u) | ((f << 16) & 0x0FFF0000u);
    uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)mmio + 1536);
    if ((h & 0x00000001u) == 0) {
        uint32_t res = ext_0835ec28(a0, a1, a2, h);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)misc + 28) = 0x000000FFu;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)misc + 20) = 0u;
        return res;
    }
    uint32_t h2 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)mmio + 1544);
    if ((int32_t)(h2 << 0x00000018u) >= 0) {
        uint32_t res = ext_0835ec28(a0, a1, a2, h2);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)misc + 28) = 0x000000FFu;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)misc + 20) = 0u;
        return res;
    }
    uint32_t rec = *(volatile uint32_t *)((uint8_t *)(uintptr_t)misc + 36);
    uint32_t p0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)rec + 12);
    uint32_t b = *(volatile uint8_t *)(uintptr_t)rec;
    ext_0835e5b8(p0 + 0x00000048u, b, a2, h2);
    uint32_t res = ext_08365b34(
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)rec + 276), b, a2, h2);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)mmio + 416) = 0x0000002Bu;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)mmio + 420) = (uint8_t)1u;
    uint32_t t = *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x14245CB0u + 4);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)rec + 12) + 80) = t;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)rec + 12) + 88) = t;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)rec + 88) = t;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)misc + 20) = 0x0401295Du;
    return res;
}
