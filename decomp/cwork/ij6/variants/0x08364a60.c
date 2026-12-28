/*
 * app_fn_08364A60 -- S865 stock function at 0x08364a60.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. A descriptor-table update:
 * index 8 (byte at 0x0402445C) returns the entry value
 * untouched. Otherwise, with a non-negative signed byte
 * at the descriptor's +1689 pointer + 1692, it bumps the
 * byte at the +1412 pointer + mode (byte at
 * 0xB0010000 + 414) + 100 through ext_08364988, clamps it
 * to 0x20 when above 0x1F, and when it then exceeds 6
 * runs ext_0836240c / ext_08361d18 and clears it. Finally
 * it increments the halfword at 0x14244D3C + 4 when the
 * descriptor's +1400 byte equals the byte at
 * 0x14244D46 + 4.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08361d18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0836240c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08364988(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08364a60(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg3;
    uint32_t mode = *(volatile uint8_t *)(uintptr_t)(0xB0010000u + 414);
    uint32_t idx = *(volatile uint8_t *)(uintptr_t)0x0402445Cu;
    if (idx == 8)
        return arg0;
    uint32_t desc = 0x1B4u * idx + 0x04025B98u;
    uint32_t ret = arg0;
    uint32_t p = desc + *(volatile uint8_t *)(uintptr_t)(desc + 1689);
    int8_t sb = (int8_t)*(volatile uint8_t *)(uintptr_t)(p + 1692);
    if (sb >= 0) {
        uint32_t w = *(volatile uint32_t *)(uintptr_t)(desc + 1412);
        uint32_t ptr = w + mode;
        uint32_t cur = *(volatile uint8_t *)(uintptr_t)(ptr + 100);
        uint32_t v = ext_08364988(arg0, cur, arg2, w);
        ret = v + cur;
        *(volatile uint8_t *)(uintptr_t)(ptr + 100) = (uint8_t)ret;
        uint32_t ptr2 = *(volatile uint32_t *)(uintptr_t)(desc + 1412) + mode;
        uint32_t b2 = *(volatile uint8_t *)(uintptr_t)(ptr2 + 100);
        if (b2 > 0x1Fu)
            *(volatile uint8_t *)(uintptr_t)(ptr2 + 100) = 0x20u;
        uint32_t b3 = *(volatile uint8_t *)(uintptr_t)(
            *(volatile uint32_t *)(uintptr_t)(desc + 1412) + mode + 100);
        if (b3 > 6u) {
            uint32_t v2 = ext_0836240c(
                *(volatile uint8_t *)(uintptr_t)(desc + 1400), 0, 2, b3);
            ret = v2;
            if (v2 != 0) {
                ret = ext_08361d18(v2, mode, 2, b3);
                *(volatile uint8_t *)(uintptr_t)(
                    *(volatile uint32_t *)(uintptr_t)(desc + 1412) + mode + 100) = 0;
            }
        }
    }
    uint32_t bA = *(volatile uint8_t *)(uintptr_t)(desc + 1400);
    uint32_t bB = *(volatile uint8_t *)(uintptr_t)(0x14244D46u + 4);
    if (bA == bB) {
        uint32_t hw = *(volatile uint16_t *)(uintptr_t)(0x14244D3Cu + 4);
        *(volatile uint16_t *)(uintptr_t)(0x14244D3Cu + 4) = (uint16_t)(hw + 1);
    }
    return ret;
}
