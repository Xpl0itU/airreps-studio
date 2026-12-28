/*
 * app_fn_08361CA4 -- S865 stock function at 0x08361ca4.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. It runs ext_08366168, takes
 * the target pointer from the word at 0x04025B98 + 216,
 * stamps it (halfword 0xC at +0, 0xFF at +9, 0 at +10, 3
 * at +12, the entry bytes at +13 and +14) and returns
 * the pointer.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08366168(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08361ca4(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg2; (void)arg3;
    uint32_t tgt = *(volatile uint32_t *)(uintptr_t)(0x04025B98u + 216);
    ext_08366168(1, 0x06058F6Fu, 1, arg0);
    *(volatile uint16_t *)(uintptr_t)tgt = 0xCu;
    *(volatile uint8_t *)(uintptr_t)(tgt + 9) = 0xFFu;
    *(volatile uint8_t *)(uintptr_t)(tgt + 10) = 0;
    *(volatile uint8_t *)(uintptr_t)(tgt + 12) = 3;
    *(volatile uint8_t *)(uintptr_t)(tgt + 13) = (uint8_t)arg0;
    *(volatile uint8_t *)(uintptr_t)(tgt + 14) = (uint8_t)arg1;
    return tgt;
}
