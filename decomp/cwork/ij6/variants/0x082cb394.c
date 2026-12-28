/*
 * app_fn_082CB394 -- S865 stock function at 0x082cb394.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. A state loop over the record's
 * first byte, logging through ext_081fd344 and probing
 * the list head at 0x14242DCC through ext_082d2d38 each
 * pass (a failed probe returns 1): state 0 builds through
 * ext_082d287c, stamps the head's +170 halfword, submits
 * through ext_08309150 / ext_0829b5d8 and advances to 1;
 * state 1 runs ext_082d2e18 / ext_0829b870 and advances
 * to 2; state 2 builds through ext_082abd14 and either
 * links the head's +680 node (ext_082abc2c, return 2) or
 * logs the miss through ext_081fd344 / ext_08309150 and
 * returns 2 (1 when the build fails); any other state
 * logs through ext_08267dd4 and returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b870(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d287c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082cb394(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2; (void)arg3;
    uint32_t head = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
    for (;;) {
        uint32_t state = *(volatile uint8_t *)(uintptr_t)rec;
        ext_081fd344(0, 0x060C9820u, 1, state);
        uint32_t probe = *(volatile uint8_t *)(uintptr_t)(head + 4);
        if (ext_082d2d38(probe, rec, 1, state) == 0)
            return 1;
        state = *(volatile uint8_t *)(uintptr_t)rec;
        if (state == 1) {
            uint32_t v = ext_082d2e18(rec, rec, 1, state);
            ext_0829b870(head, v, 1, state);
            *(volatile uint8_t *)(uintptr_t)rec = 2;
            continue;
        }
        if (state == 2) {
            uint32_t node = ext_082abd14(4, 0x38u, 1, state);
            if (node == 0)
                return 1;
            uint32_t inner = *(volatile uint32_t *)(uintptr_t)(head + 680);
            if (inner == 0) {
                ext_081fd344(0, 0x060C9856u, inner, state);
                ext_08309150(node, 0x060C9856u, inner, state);
                return 2;
            }
            uint32_t dst = node + *(volatile uint16_t *)(uintptr_t)node;
            *(volatile uint16_t *)(uintptr_t)(dst + 2) =
                *(volatile uint16_t *)(uintptr_t)inner;
            uint32_t hw170 = *(volatile uint16_t *)(uintptr_t)(head + 170);
            *(volatile uint16_t *)(uintptr_t)(dst + 4) = (uint16_t)hw170;
            ext_082abc2c(node, 0x38u, inner, hw170);
            return 2;
        }
        if (state == 0) {
            uint32_t v = *(volatile uint8_t *)(uintptr_t)(rec + 1) | 0x6Eu;
            uint32_t node = ext_082d287c(head + 0x334u, v, 1, state);
            if (node == 0)
                return 0;
            uint32_t dst = node + *(volatile uint16_t *)(uintptr_t)node;
            uint32_t hw = *(volatile uint16_t *)(uintptr_t)(dst + 1);
            *(volatile uint16_t *)(uintptr_t)(head + 170) = (uint16_t)hw;
            ext_08309150(node, v, 1, hw);
            uint32_t q = ext_0829b5d8(8, v, 1, hw);
            *(volatile uint8_t *)(uintptr_t)rec = 1;
            *(volatile uint16_t *)(uintptr_t)(rec + 8) = (uint16_t)q;
            continue;
        }
        ext_08267dd4(0x0832E881u, 0x0833050Eu, 0x126u, state);
        return 0;
    }
}
