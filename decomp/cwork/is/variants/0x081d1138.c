/*
 * poll_status_until_clear__081d1138 -- S865 stock function at 0x081d1138.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0730(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d0f54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t poll_status_until_clear__081d1138(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    uint8_t fbuf[8];
    for (volatile uint8_t *zp = fbuf; zp < fbuf + 8; zp++) *zp = 0;
    *(uint32_t *)(fbuf + 4) = 0x01078000u;
    uint32_t slot = (uint32_t)(uintptr_t)(fbuf + 4);
    uint32_t cnt = 0x3Du;
    for (;;) {
        uint32_t v = ext_081d0730(2u, 0x6Bu, slot, 4u);
        if ((v & 0xFFu) == 0) break;
        cnt = (cnt - 1u) & 0xFFu;
        if (cnt == 0) {
            uint32_t t = ext_08309e10(0x08339318u, 0x0600428Du, 0u, 4u);
            ext_081d0f54(t, 0x0600428Du, 0u, 4u);
            break;
        }
    }
    return 1u;
}
