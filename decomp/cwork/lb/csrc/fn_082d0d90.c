/*
 * app_fn_082D0D90 -- S865 stock function at 0x082d0d90.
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

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cc082(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083090a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082d0d90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) ext_08309150(a2, a1, a2, a3);
    uint32_t cnt = *(volatile uint16_t *)(uintptr_t)0x14242FCCu;
    *(volatile uint16_t *)(uintptr_t)0x14242FCCu = (uint16_t)(cnt + 1u);
    uint32_t p = a2 + *(volatile uint16_t *)(uintptr_t)a2;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p - 7) = (uint8_t)a1;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)p - 6) = (uint16_t)cnt;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)a0;
    if (b == 0) {
        uint32_t b5 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 5);
        if (b5 == 0) ext_082cc082(a2, a0 + 0x324u, cnt, b5);
        ext_083090a0(a0 + 0x334u, a2, cnt, b5);
        return a0;
    }
    if (b == 1u) {
        uint32_t q = a2 + *(volatile uint16_t *)(uintptr_t)a2;
        uint32_t b8 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)q - 8);
        if (b8 == 6u) {
            uint32_t b2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)q - 2);
            if (b2 != 0)
                ext_08267dd4(0x0832E881u, 0x083306B4u, 0x779u, b2);
            ext_083090a0(a0 + 0x19Cu, a2, cnt, b2);
            return a0;
        }
        ext_083090a0(a0 + 0x190u, a2, cnt, b8);
        return a0;
    }
    ext_08267dd4(0x0832E881u, 0x083306B4u, 0x781u, b);
    return a0;
}
