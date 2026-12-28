/*
 * app_fn_082609B8 -- S865 stock function at 0x082609b8.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The render's frame stores at +1000/+1004 only
 * restate the argument and the result in a local
 * descriptor nothing reads back; they are dropped
 * as scaffolding.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d6b70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082609b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    const uint32_t g = 0x1423B45Bu;
    uint32_t flag = *(volatile uint8_t *)(uintptr_t)g;
    ext_08309260(0x08339008u, 0x060BD4A9u, 2u, flag);
    uint32_t flag2 = *(volatile uint8_t *)(uintptr_t)g;
    uint32_t res;
    if (a0 == 0) {
        if (flag2 == 0) {
            res = 0xFFFFFFFFu;
        } else {
            *(volatile uint8_t *)(uintptr_t)g = 0u;
            res = ext_081d6b70(2u, 0u, 2u, flag2);
        }
    } else {
        if (flag2 != 0) {
            res = 0xFFFFFFFFu;
        } else {
            *(volatile uint8_t *)(uintptr_t)g = 1u;
            res = ext_081d6b70(2u, 1u, 2u, flag2);
        }
    }
    (void)res;
    uint32_t flag3 = *(volatile uint8_t *)(uintptr_t)g;
    return ext_08309260(0x08339008u, 0x060BD507u, 3u, flag3);
}
