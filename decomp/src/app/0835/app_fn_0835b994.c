/*
 * app_fn_0835B994 -- S865 stock function at 0x0835b994.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead (their
 * restores are never used), so no frame is retained. The
 * argument registers of the middle callees are the values
 * tracked in a1 / ctr2 / h below, exactly as the render
 * leaves them.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342ba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834baf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e14c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e598(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08365b34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08365cf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0835b994(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a3;
    uint32_t tbl = 0x04025B98u;
    uint32_t mmio = 0xB0010000u;
    uint32_t p = *(volatile uint32_t *)((uint8_t *)(uintptr_t)tbl + 556);
    uint32_t a = *(volatile uint32_t *)((uint8_t *)(uintptr_t)p + 12);
    uint32_t c = *(volatile uint32_t *)((uint8_t *)(uintptr_t)p + 4);
    uint32_t t0 = ext_0834baf4(0x00000014u, a1, a2, p);
    uint32_t ctr = 0x14245C34u;
    *(volatile uint32_t *)(uintptr_t)ctr =
        *(volatile uint32_t *)(uintptr_t)ctr + 1u;
    uint32_t ctr2 = 0x14245CF6u;
    uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)ctr2 + 8) + 1u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)ctr2 + 8) = (uint16_t)h;
    ext_0835e14c(t0, a1, ctr2, h);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)mmio + 388) = c;
    ext_0835e598(a + 0x00000048u, a1, ctr2, h);
    ext_08365b34(*(volatile uint16_t *)((uint8_t *)(uintptr_t)tbl + 688),
                 a1, ctr2, h);
    ext_08365cf4(*(volatile uint16_t *)((uint8_t *)(uintptr_t)tbl + 690),
                 a1, ctr2, h);
    uint32_t res = ext_08342ba0(0x14245C54u, a, 0x00000005u, h);
    *(volatile uint32_t *)(uintptr_t)a =
        ~*(volatile uint32_t *)(uintptr_t)a;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)mmio + 416) = 0x000000E3u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)mmio + 420) = (uint8_t)1u;
    uint32_t misc = 0x0402445Cu;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)tbl + 538) = (uint16_t)0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)misc + 32) = (uint8_t)0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)misc + 28) = 0x00000006u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)misc + 20) = 0x04019569u;
    return res;
}
