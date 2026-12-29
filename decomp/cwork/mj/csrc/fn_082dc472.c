/*
 * app_fn_082DC472 -- S865 stock function at 0x082dc472.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The record copy mixes direct field
 * copies with four block-copy callees; the offsets are
 * transcribed exactly, including the byte at source + 57
 * stored as a halfword at destination + 60. The return
 * value is the last block copy's result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082dc472(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t w = *(volatile uint32_t *)(uintptr_t)a1;
    *(volatile uint32_t *)(uintptr_t)a0 = w;
    ext_08309de0(a0 + 0x00000004u, a1 + 0x00000004u, 0x00000003u, w);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 7) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 7) | 0x00000001u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 8) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 7);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 9) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 8);
    uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 10);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 10) = (uint16_t)h;
    ext_08309de0(a0 + 0x0000000Cu, a1 + 0x0000000Cu, 0x00000005u, h);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 17) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 17);
    uint32_t h2 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 18);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 18) = (uint16_t)h2;
    ext_08309de0(a0 + 0x00000014u, a1 + 0x00000014u, 0x00000008u, h2);
    uint32_t res = ext_08309de0(a0 + 0x0000001Cu, a1 + 0x0000001Cu,
                                0x00000010u, h2);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 44) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 44);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 48) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 48);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 52) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 52);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 56) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 56);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 60) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 57);
    return res;
}
