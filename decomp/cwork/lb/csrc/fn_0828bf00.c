/*
 * app_fn_0828BF00 -- S865 stock function at 0x0828bf00.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826be5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281eba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0828bf00(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t avail = a1;
    uint32_t ret = a0;
    for (;;) {
        uint32_t rec = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 31);
        if (rec == 0 || avail == 0)
            return ret;
        uint32_t f4 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)rec + 4);
        uint32_t f6 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)rec + 6);
        uint32_t dec = f4 - 1u;
        uint32_t cnt = dec & 0xFFFFu;
        uint32_t need = (cnt - f6) & 0xFFFFu;
        if (avail >= need) {
            ext_08281eba(a0 + 0x1Fu, 0u, dec, need);
            ext_0826be5c(rec, 0u, dec, need);
            avail = (avail + (f6 - cnt)) & 0xFFFFu;
            ret = ext_081fc2e4(0x0832D44Fu, 0x0602FC47u, 1u, rec);
        } else {
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)rec + 6) =
                (uint16_t)(f6 + avail);
            avail = 0;
        }
    }
}
