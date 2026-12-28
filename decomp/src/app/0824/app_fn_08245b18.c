/*
 * app_fn_08245B18 -- S865 stock function at 0x08245b18.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. Straight-line register-block
 * setup at 0x1423A6B0: the render's IT-block pair is the
 * conditional mode value (1 when the byte at the block
 * base is nonzero, else 3), and the call arguments flow
 * from it as transcribed. Returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824554c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082455be(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08245604(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082458c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08245b18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    const uint32_t G = 0x1423A6B0u;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)G;
    uint32_t mode = (b != 0) ? 1u : 3u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)G + 158) = 1u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 160) = 1u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)G + 162) = 0x940u;
    ext_08245604(G, 2u, 4u, mode);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)G + 554) = 1u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 556) = 1u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)G + 558) = 0x940u;
    ext_082455be(G, 4u, mode, mode);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)G + 950) = 0x102u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)G + 954) = 0xD3Fu;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 952) = 1u;
    ext_082458c8(G, 4u, mode, 0xD3Fu);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)G + 10) = 0x101u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)G + 12) = 0x101u;
    uint32_t b20 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x1423A680u
                                         + 20);
    ext_0824554c(G, b20, mode, 0x1423A680u);
    return 0;
}
