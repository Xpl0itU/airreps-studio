/*
 * app_fn_082DE19C -- S865 stock function at 0x082de19c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. When the flag byte is already set
 * the function returns its first argument untouched;
 * otherwise it builds the record from the two fixed
 * register blocks, byte by byte in the render's order,
 * and publishes the fields.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08308bd0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309180(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082de19c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t base = 0x04025B98u;
    uint32_t flag = *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 224);
    if (flag != 0)
        return a0;
    uint32_t end = *(volatile uint16_t *)(uintptr_t)a0 + a0;
    uint32_t u = ext_08309180(0x00000040u, a1, a2, a3);
    uint32_t rec = *(volatile uint32_t *)((uint8_t *)(uintptr_t)u + 12);
    uint32_t blk1 = 0xB0010188u;
    uint32_t blk2 = 0xB0010190u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 6) =
        *(volatile uint8_t *)(uintptr_t)blk1;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 7) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)blk1 + 1);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 8) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)blk1 + 2);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 9) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)blk1 + 3);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 10) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)blk1 + 4);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 11) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)blk1 + 5);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 0) =
        *(volatile uint8_t *)(uintptr_t)blk2;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 1) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)blk2 + 1);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 2) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)blk2 + 2);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 3) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)blk2 + 3);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 4) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)blk2 + 4);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 5) = (uint8_t)1u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 228) = u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 236) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)end + 4);
    uint32_t b1 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)end + 1);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 225) = (uint8_t)b1;
    uint32_t b3 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)blk2 + 3);
    uint32_t b4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)blk2 + 4);
    uint32_t w = ext_08308bd0(*(volatile uint8_t *)(uintptr_t)u, b3, b4, b1);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)base + 256) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)end + 2);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)base + 254) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)end + 8);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)base + 250) = (uint16_t)flag;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 240) = w;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 244) = w;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)base + 252) = (uint16_t)flag;
    uint32_t p = *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 228);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 28) = (uint8_t)1u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 228) + 50) =
        (uint16_t)flag;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 228) + 24) =
        (uint16_t)flag;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 224) = (uint8_t)1u;
    return w;
}
