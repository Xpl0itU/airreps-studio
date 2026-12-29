/*
 * app_fn_083484C0 -- S865 stock function at 0x083484c0.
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

uint32_t ext_0834805c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366848(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_083484c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_0834805c(a0, a1, a2, a3);
    if (v != 0) return v;
    const uint32_t g = 0x14244D50u;
    uint32_t n = *(volatile uint8_t *)(uintptr_t)g;
    uint32_t flag;
    if (n != 0) {
        uint32_t b444 = *(volatile uint8_t *)(uintptr_t)(g + 444u);
        if (b444 != 0)
            return ext_08366848(0x0832E881u, 0x08330E56u, 0x14Bu, b444);
        flag = 1u;
    } else {
        flag = 0u;
    }
    uint32_t off = flag * 0x1BCu;
    uint32_t addr = g + off;
    *(volatile uint8_t *)(uintptr_t)(g + off) = 1u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)addr + 4) = 0u;
    if (a0 > 4u)
        ext_08366848(0x0832E881u, 0x08330E56u, 0x146u, 0u);
    uint32_t rec = 0x1BCu * flag + g;
    uint32_t val = 0x1B4u * a0 + 0x04026110u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)rec + 8) = val;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 4) = 1u;
    return val;
}
