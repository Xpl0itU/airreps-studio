/*
 * app_fn_081F2E9C -- S865 stock function at 0x081f2e9c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame record stores are dead
 * (never read back, no address escapes), so no frame is
 * retained. The return value is the allocation, or 0
 * when it fails.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ecd40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f2e9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t u = ext_081fdb00(a0, a1, a2, a3);
    ext_08309260(0x083393DCu, 0x06023E34u, 0x00000008u, u);
    uint32_t key = *(volatile uint8_t *)(uintptr_t)0x14230E60u;
    uint32_t v = ext_081f4214(0x0000005Bu, 0x00000E15u, 0x0000000Bu,
                              key);
    if (v == 0)
        return 0;
    *(volatile uint8_t *)(uintptr_t)v = (uint8_t)0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 1) = (uint8_t)2u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)v + 2) = (uint16_t)a0;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 4) = (uint8_t)0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 5) = (uint8_t)0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 6) = (uint8_t)0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 7) = (uint8_t)0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 8) = (uint8_t)0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 9) = (uint8_t)0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 10) = (uint8_t)0u;
    /* OC Phase 1 (NX R1 F12): stock tail-branches to
     * 0x081ecd40 with r0 = v, r1 = the global byte re-read
     * after the allocation, r2 = 0xB and r3 = the byte as
     * first read; restore it and return its result. */
    uint32_t key2 = *(volatile uint8_t *)(uintptr_t)0x14230E60u;
    return ext_081ecd40(v, key2, 0x0000000Bu, key);
}
