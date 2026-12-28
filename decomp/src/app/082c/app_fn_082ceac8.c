/*
 * app_fn_082CEAC8 -- S865 stock function at 0x082ceac8.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. A state loop over the byte at
 * the entry record: each pass probes the current node
 * (head at 0x14242DCC) through ext_082d2d38 and dispatches
 * on the state byte -- 1 runs the ext_082ce492 build, 2
 * runs the ext_082abd14 build, 0 runs the ext_082d261e
 * build, anything else logs through ext_08267dd4 and
 * returns 0; a failed probe returns 1. Entry a1/a2 are
 * only forwarded; a3 is overwritten before it is read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ce492(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d261e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082ceac8(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1;
    uint32_t node = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
    uint32_t c2 = arg2, c3 = arg3;
    for (;;) {
        uint32_t probe = *(volatile uint8_t *)(uintptr_t)(node + 4);
        if (ext_082d2d38(probe, rec, c2, c3) == 0)
            return 1;
        uint32_t state = *(volatile uint8_t *)(uintptr_t)rec;
        if (state == 1) {
            uint32_t r = ext_082d2e18(rec, rec, c2, c3);
            ext_082ce492(node, r, c2, c3);
            *(volatile uint8_t *)(uintptr_t)rec = 2;
            continue;
        }
        if (state == 2) {
            uint32_t r = ext_082abd14(6, 0xE9u, c2, c3);
            if (r == 0)
                return 1;
            uint32_t dst = r + *(volatile uint16_t *)(uintptr_t)r;
            uint32_t src = *(volatile uint32_t *)(uintptr_t)(node + 680);
            *(volatile uint16_t *)(uintptr_t)(dst + 4) =
                *(volatile uint16_t *)(uintptr_t)src;
            *(volatile uint8_t *)(uintptr_t)(dst + 2) = 3;
            *(volatile uint16_t *)(uintptr_t)(dst + 6) =
                *(volatile uint16_t *)(uintptr_t)(node + 656);
            *(volatile uint8_t *)(uintptr_t)(dst + 3) = 0;
            ext_082abc2c(r, 0xE9u, 0, dst);
            return state;
        }
        if (state == 0) {
            uint32_t v = *(volatile uint8_t *)(uintptr_t)(rec + 1) | 0xEAu;
            c2 = 2;
            c3 = 1;
            uint32_t r = ext_082d261e(
                *(volatile uint32_t *)(uintptr_t)0x14242DCCu + 0x334u, v, c2, c3);
            if (r == 0)
                return 0;
            uint32_t dst = r + *(volatile uint16_t *)(uintptr_t)r;
            uint32_t hw2 = *(volatile uint16_t *)(uintptr_t)(dst + 2);
            *(volatile uint16_t *)(uintptr_t)(node + 656) = (uint16_t)hw2;
            c3 = hw2;
            ext_08309150(r, v, c2, c3);
            uint32_t q = ext_0829b5d8(4, v, c2, c3);
            *(volatile uint8_t *)(uintptr_t)rec = 1;
            *(volatile uint16_t *)(uintptr_t)(rec + 8) = (uint16_t)q;
            continue;
        }
        ext_08267dd4(0x0832E881u, 0x08330604u, 0x47Au, c3);
        return 0;
    }
}
