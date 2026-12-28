/*
 * app_fn_082B5B2C -- S865 stock function at 0x082b5b2c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The render's shift test on the
 * second flag byte is its bit-0 test (<< 0x1F sign),
 * transcribed as such. The return value is the slot
 * pointer, or 0 on the sign-bit arm.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082afdf8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082b5b2c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t slot, tag;
    if ((*(volatile uint8_t *)((uint8_t *)(uintptr_t)0x14242404u + 1048)
         & 0x00000001u) == 0) {
        slot = 0x14242404u + 0x00000418u;
        tag = 0;
    } else {
        if ((*(volatile uint8_t *)((uint8_t *)(uintptr_t)0x14242404u + 1168)
             & 0x00000001u) != 0)
            return 0;
        slot = 0x14242404u + 0x00000490u;
        tag = 1;
    }
    uint32_t c = *(volatile uint8_t *)(uintptr_t)slot;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)slot + 1) = (uint8_t)a0;
    uint32_t set = c | 0x00000001u;
    *(volatile uint8_t *)(uintptr_t)slot = (uint8_t)set;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)slot + 2) = (uint8_t)tag;
    uint32_t u = ext_082afdf8(a0, a1, set, tag);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)slot + 3) = (uint8_t)u;
    return slot;
}
