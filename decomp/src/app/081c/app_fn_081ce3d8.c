/*
 * app_fn_081CE3D8 -- S865 stock function at 0x081ce3d8.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. Notifies ext_08309260, then --
 * only for a nonzero entry value -- sets a sequence of
 * bits in the peripheral words at 0xA2020280 and
 * 0xA2020288, stores the value's low byte to the cell at
 * 0x1420947C, and returns the notify result. Entry
 * a1/a2/a3 are overwritten before they are read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081ce3d8(uint32_t val, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2; (void)arg3;
    uint32_t res = ext_08309260(0x08339318u, 0x060027BEu, 1, val);
    if (val != 0) {
        *(volatile uint32_t *)(uintptr_t)(0xA2020000u + 640) |= 0x100u;
        *(volatile uint32_t *)(uintptr_t)(0xA2020000u + 648) |= 0x1u;
        *(volatile uint32_t *)(uintptr_t)(0xA2020000u + 648) |= 0x100u;
        *(volatile uint32_t *)(uintptr_t)(0xA2020000u + 648) |= 0x10000u;
    }
    *(volatile uint8_t *)(uintptr_t)0x1420947Cu = (uint8_t)val;
    return res;
}
