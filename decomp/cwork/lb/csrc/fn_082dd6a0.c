/*
 * app_fn_082DD6A0 -- S865 stock function at 0x082DD6A0.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render loops three times
 * over a record at 0x14245928 (step 0x64) and a second at
 * 0x04028204 (step 0x170); its arguments are unused. Each
 * gated block copies fields into its frame, but no frame
 * slot is ever reloaded and no frame address is passed to
 * a call, so those copies are not reproduced. The one
 * value every gated block derives is (byte - 5) & 0xFF
 * from the byte at the second record. Proof is the fw-opt
 * adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082dd6a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t last = a0;
    uint32_t rec = 0x14245928u;
    uint32_t src = 0x04028204u;
    for (uint32_t i = 0; i != 3u; i++) {
        uint32_t b1 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 1);
        if ((b1 & 9u) != 0) {
            uint32_t b0 = *(volatile uint8_t *)(uintptr_t)src;
            uint32_t d = (b0 - 5u) & 0xFFu;
            uint32_t b40 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 40);
            if (b40 != 0) {
                last = ext_081fd344(1u, 0x060CF846u, 8u, d);
                last = ext_082665c0(rec + 0x28u, 0u, 0x18u, d);
            }
            uint32_t h26 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)rec + 26);
            if (h26 != 0) {
                uint32_t p16 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)src + 16);
                if (p16 != 0) {
                    uint32_t h136 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)src + 136);
                    if (h136 == 0) {
                        last = ext_081fd344(1u, 0x060CF8CBu, 7u, d);
                        last = ext_082665c0(rec + 0x1Au, h136, 8u, d);
                    }
                }
            }
            uint32_t h78 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)rec + 78);
            if (h78 != 0) {
                last = ext_081fd344(1u, 0x060CF928u, 10u, d);
                last = ext_082665c0(rec + 0x44u, 0u, 0x20u, d);
            }
            uint32_t b21 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 21);
            if (b21 != 0) {
                last = ext_081fd344(1u, 0x060CF9DFu, 3u, d);
                *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 21) = 0u;
            }
        }
        rec += 0x64u;
        src += 0x170u;
    }
    return last;
}
