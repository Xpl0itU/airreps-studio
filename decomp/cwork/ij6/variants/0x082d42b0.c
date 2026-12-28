/*
 * app_fn_082D42B0 -- S865 stock function at 0x082d42b0.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. Unless the halfword behind the
 * record's +680 pointer equals 0x80, it allocates through
 * ext_08309bb0, stamps the new block (length 0xC, bytes 5,
 * 4, 0, 0x81, 0, 0 at +12..+17) and submits it through
 * ext_082abc2c, then drains the pending halfword at
 * 0x14245C2C through ext_081fd344 and clears it. It then
 * looks the record's head halfword up through
 * ext_082abf4c (0 on a miss), submits the hit through
 * ext_082abc2c, and if the slot at 0x14242DCC + 132 is
 * set, patches its +5 byte to 2, submits it too and
 * clears the slot; returns 1 on a hit.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abf4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309bb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082d42b0(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint32_t head = *(volatile uint32_t *)(uintptr_t)(rec + 680);
    uint32_t probe = *(volatile uint16_t *)(uintptr_t)head;
    uint32_t c2 = arg2;
    if (probe != 0x80u) {
        uint32_t v = ext_08309bb0(0x12u, 2, arg2, arg3);
        if (v != 0) {
            *(volatile uint16_t *)(uintptr_t)v = 0xCu;
            *(volatile uint8_t *)(uintptr_t)(v + 12) = 5;
            *(volatile uint8_t *)(uintptr_t)(v + 13) = 4;
            *(volatile uint8_t *)(uintptr_t)(v + 14) = 0;
            *(volatile uint8_t *)(uintptr_t)(v + 15) = (uint8_t)~0x7Eu;
            *(volatile uint8_t *)(uintptr_t)(v + 16) = 0;
            *(volatile uint8_t *)(uintptr_t)(v + 17) = 0;
            ext_082abc2c(v, ~0x7Eu, 0, v + 12);
        } else {
            ext_082abc2c(v, arg1, arg2, arg3);
        }
        uint32_t hw2 = *(volatile uint16_t *)(uintptr_t)0x14245C2Cu;
        ext_081fd344(0, 0x0605A662u, 1, hw2);
        *(volatile uint16_t *)(uintptr_t)0x14245C2Cu = 0;
        c2 = 1;
    }
    uint32_t p = *(volatile uint32_t *)(uintptr_t)(rec + 680);
    uint32_t v = ext_082abf4c(*(volatile uint16_t *)(uintptr_t)p, arg1, c2, p);
    if (v == 0)
        return 0;
    ext_082abc2c(v, arg1, c2, p);
    uint32_t q = *(volatile uint32_t *)(uintptr_t)(0x14242DCCu + 132);
    if (q != 0) {
        uint32_t dst = q + *(volatile uint16_t *)(uintptr_t)q;
        *(volatile uint8_t *)(uintptr_t)(dst + 5) = 2;
        ext_082abc2c(*(volatile uint32_t *)(uintptr_t)(0x14242DCCu + 132),
                     arg1, 2, dst);
        *(volatile uint32_t *)(uintptr_t)(0x14242DCCu + 132) = 0;
    }
    return 1;
}
