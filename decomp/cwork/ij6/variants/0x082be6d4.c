/*
 * app_fn_082BE6D4 -- S865 stock function at 0x082be6d4.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. A state loop over the byte at
 * the record, probing the list head at 0x14242DCC through
 * ext_082d2da8 (a failed probe returns 1): state 0
 * allocates a token through ext_0829b5d8, stores it at
 * +8 and advances to state 1; state 1 runs the
 * ext_0829b5ce / ext_082d2e3c / ext_0829bce2 /
 * ext_082abd62 chain, stores the token at +8, advances
 * to state 2 and returns 0; state 2 builds a block
 * through ext_082d287c and the record's +12 pointer,
 * submits it through ext_082d2e3c / ext_082abc2c /
 * ext_08309150 and returns 2 (0 if the build failed);
 * any other state returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0829b5ce(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829bce2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd62(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d287c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2da8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082be6d4(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1;
    uint32_t head = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
    for (;;) {
        uint32_t probe = *(volatile uint8_t *)(uintptr_t)(head + 4);
        if (ext_082d2da8(probe, rec, arg2, arg3) == 0)
            return 1;
        uint32_t state = *(volatile uint8_t *)(uintptr_t)rec;
        if (state == 1) {
            uint32_t w = *(volatile uint32_t *)(uintptr_t)(rec + 12);
            ext_0829b5ce(probe, state, w, arg3);
            uint32_t r = ext_082d2e3c(rec, state, w, arg3);
            uint32_t hd = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
            ext_0829bce2(hd, r, w, arg3);
            uint32_t t = ext_082abd62(4, r, w, arg3);
            *(volatile uint16_t *)(uintptr_t)(rec + 8) = (uint16_t)t;
            *(volatile uint8_t *)(uintptr_t)rec = 2;
            return 0;
        }
        if (state == 2) {
            uint32_t base = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
            uint32_t built = ext_082d287c(base + 0x334u, 0xBu, 6, arg3);
            if (built == 0)
                return 0;
            uint32_t q = *(volatile uint32_t *)(uintptr_t)(
                *(volatile uint32_t *)(uintptr_t)0x14242DCCu + 680);
            if (q == 0) {
                uint32_t r = ext_082d2e3c(rec, 0xBu, 6, arg3);
                ext_08309150(r, 0xBu, 6, arg3);
                ext_08309150(built, 0xBu, 6, arg3);
                return 2;
            }
            uint32_t tgt = *(volatile uint32_t *)(uintptr_t)(rec + 12);
            *(volatile uint16_t *)(uintptr_t)tgt = 0xCu;
            uint32_t len = *(volatile uint16_t *)(uintptr_t)tgt;
            *(volatile uint16_t *)(uintptr_t)(tgt + len) = 0x41Bu;
            uint32_t at = tgt + len;
            uint32_t hw = *(volatile uint16_t *)(uintptr_t)(
                *(volatile uint32_t *)(uintptr_t)(
                    *(volatile uint32_t *)(uintptr_t)0x14242DCCu + 680));
            *(volatile uint16_t *)(uintptr_t)(at + 2) = (uint16_t)hw;
            uint32_t b19 = *(volatile uint8_t *)(uintptr_t)(head + 19);
            *(volatile uint8_t *)(uintptr_t)(at + 4) = (uint8_t)b19;
            uint32_t r = ext_082d2e3c(rec, len, at, b19);
            ext_082abc2c(r, len, at, b19);
            ext_08309150(built, len, at, b19);
            return 2;
        }
        if (state == 0) {
            uint32_t t = ext_0829b5d8(0x13u, state, arg2, arg3);
            *(volatile uint8_t *)(uintptr_t)rec = 1;
            *(volatile uint16_t *)(uintptr_t)(rec + 8) = (uint16_t)t;
            continue;
        }
        return 0;
    }
}
