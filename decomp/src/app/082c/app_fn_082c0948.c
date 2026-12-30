/*
 * app_fn_082C0948 -- S865 stock function at 0x082c0948.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The body is a series of bit tests: for each bit,
 * if the bit is clear in the base record byte at
 * 0x142423D0 or in the matching byte of the first
 * argument's record, the corresponding bit of the second
 * argument's record is cleared. The two signed tests are
 * sign tests on signed bytes, as the render computes
 * them. The return value is the first argument.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082c0948(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t base = 0x142423D0u;
    if ((*(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 1) & 0x10u) == 0
        || (*(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 54) & 0x10u)
            == 0) {
        *(volatile uint8_t *)(uintptr_t)a1 =
            *(volatile uint8_t *)(uintptr_t)a1 & (uint8_t)~0x00000002u;
    }
    if ((*(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 1) & 0x20u) == 0
        || (*(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 54) & 0x20u)
            == 0) {
        *(volatile uint8_t *)(uintptr_t)a1 =
            *(volatile uint8_t *)(uintptr_t)a1 & (uint8_t)~0x00000004u;
    }
    if (*(volatile int8_t *)((uint8_t *)(uintptr_t)base + 3) >= 0
        || *(volatile int8_t *)((uint8_t *)(uintptr_t)a0 + 56) >= 0) {
        *(volatile uint8_t *)(uintptr_t)a1 =
            *(volatile uint8_t *)(uintptr_t)a1 & (uint8_t)~0x00000008u;
    }
    if ((*(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 4) & 0x01u) == 0
        || (*(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 57) & 0x01u)
            == 0) {
        *(volatile uint8_t *)(uintptr_t)a1 =
            *(volatile uint8_t *)(uintptr_t)a1 & (uint8_t)~0x00000010u;
    }
    if ((*(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 4) & 0x02u) == 0
        || (*(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 57) & 0x02u)
            == 0) {
        *(volatile uint8_t *)(uintptr_t)a1 =
            *(volatile uint8_t *)(uintptr_t)a1 & (uint8_t)~0x00000020u;
    }
    if ((*(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 5) & 0x20u) == 0
        || (*(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 58) & 0x20u)
            == 0) {
        *(volatile uint16_t *)(uintptr_t)a1 =
            *(volatile uint16_t *)(uintptr_t)a1 & (uint16_t)~0x00000140u;
    }
    if ((*(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 5) & 0x40u) == 0
        || (*(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 58) & 0x40u)
            == 0) {
        *(volatile uint16_t *)(uintptr_t)a1 =
            *(volatile uint16_t *)(uintptr_t)a1 & (uint16_t)~0x00000280u;
    }
    if (*(volatile int8_t *)((uint8_t *)(uintptr_t)base + 5) >= 0
        || *(volatile int8_t *)((uint8_t *)(uintptr_t)a0 + 58) >= 0) {
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 1) =
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 1)
            & (uint8_t)~0x00000003u;
    }
    return a0;
}
