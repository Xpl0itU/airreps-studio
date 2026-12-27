/*
 * app_fn_08245A30 -- S865 stock function at 0x08245A30.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The two stored bytes x and y
 * come from the render's IT block: 0x40/9 when the gate
 * byte at 0x1423A688 is 0 or the word at 0x1423A680 is
 * nonzero, else 0x50/6. Proof is the fw-opt adjudication
 * of this source (see RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824554c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08245604(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082458c8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08245a30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    uint32_t gate = *(volatile uint8_t *)(uintptr_t)(0x1423A680u + 8u);
    uint32_t x, y;
    if (gate == 0
        || *(volatile uint32_t *)(uintptr_t)0x1423A680u != 0) {
        x = 0x40u;
        y = 9u;
    } else {
        x = 0x50u;
        y = 6u;
    }
    volatile uint8_t *dst = (volatile uint8_t *)(uintptr_t)0x1423A6B0u;
    dst[162] = (uint8_t)x;
    dst[163] = (uint8_t)y;
    *(volatile uint16_t *)(dst + 158) = 1u;
    dst[160] = 1u;
    ext_08245604(0x1423A6B0u, 0u, 0u, 1u);
    *(volatile uint16_t *)(dst + 950) = 0x102u;
    *(volatile uint16_t *)(dst + 954) = 0x0D3Fu;
    dst[952] = 1u;
    ext_082458c8(0x1423A6B0u, 0u, 0u, 0x0D3Fu);
    uint32_t b20 = *(volatile uint8_t *)(uintptr_t)(0x1423A680u + 20u);
    *(volatile uint16_t *)(dst + 10) = 0x101u;
    *(volatile uint16_t *)(dst + 12) = 0x101u;
    ext_0824554c(0x1423A6B0u, b20, 0u, 0x101u);
    return 0u;
}
