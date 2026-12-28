/*
 * app_fn_08239DC0 -- S865 stock function at 0x08239dc0.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's IT-block
 * conditional move is an unsigned minimum, transcribed as
 * such.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083056c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08239dc0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    if (a0 == 0)
        return 0xFFFFFFFFu;
    if (*(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 25) != 3u)
        return 0xFFFFFFFFu;
    uint32_t q = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 28);
    uint32_t flag = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 24);
    uint32_t b58 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)q + 58);
    uint32_t w68 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)q + 68);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 44) = (uint8_t)b58;
    uint32_t w60 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)q + 60);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 48) = w60;
    if (flag != 0) {
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 84) = w68;
        return 0;
    }
    uint32_t lo = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 80);
    uint32_t hi = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 92);
    uint32_t take = w68 >= lo ? lo : w68;
    ext_083056c4(hi, hi + take, lo - take, w60);
    uint32_t cur = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 80);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 80) = cur - take;
    return 0;
}
