/*
 * app_fn_082DFC2C -- S865 stock function at 0x082dfc2c.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. It indexes a descriptor table
 * at 0x04025B98 (stride 0x1B4) by the byte at
 * record + *(uint16_t*)record - 2 and drains two slots:
 * a nonzero word at +1684 runs the ext_081fd344 /
 * ext_0830a070 / ext_08309150 chain (id 0x060D1025,
 * decrementing the counter at 0x14242F4C, the slot word
 * reloaded before each call) and is then zeroed; a
 * nonzero word at +1712 runs the same chain with id
 * 0x060D1078 and is zeroed. Returns the last chain
 * result, or record + *(uint16_t*)record when both slots
 * are empty. Entry a1/a2/a3 are overwritten before they
 * are read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a070(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082dfc2c(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2; (void)arg3;
    uint32_t hw = *(volatile uint16_t *)(uintptr_t)rec;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)(rec + hw - 2);
    uint32_t desc = 0x1B4u * b + 0x04025B98u;
    uint32_t v = rec + hw;
    uint32_t w = *(volatile uint32_t *)(uintptr_t)(desc + 1684);
    if (w != 0) {
        *(volatile uint32_t *)(uintptr_t)0x14242F4Cu -= 1;
        v = ext_081fd344(1, 0x060D1025u, 1, w);
        v = ext_0830a070(*(volatile uint32_t *)(uintptr_t)(desc + 1684),
                         0x060D1025u, 1, w);
        v = ext_08309150(*(volatile uint32_t *)(uintptr_t)(desc + 1684),
                         0x060D1025u, 1, w);
        *(volatile uint32_t *)(uintptr_t)(desc + 1684) = 0;
    }
    uint32_t w2 = *(volatile uint32_t *)(uintptr_t)(desc + 1712);
    if (w2 != 0) {
        v = ext_081fd344(1, 0x060D1078u, 1, w2);
        v = ext_0830a070(*(volatile uint32_t *)(uintptr_t)(desc + 1712),
                         0x060D1078u, 1, w2);
        v = ext_08309150(*(volatile uint32_t *)(uintptr_t)(desc + 1712),
                         0x060D1078u, 1, w2);
        *(volatile uint32_t *)(uintptr_t)(desc + 1712) = 0;
    }
    return v;
}
