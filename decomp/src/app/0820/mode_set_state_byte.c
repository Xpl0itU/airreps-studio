/*
 * mode_set_state_byte -- S865 stock function at 0x08209d9c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. Modes 5 and 7 share the probe call
 * and differ only in the extra halfword flag set on the
 * failure arm; mode 2 clears the byte; anything else
 * returns 0x03FFFFF1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t build_and_send_record_3(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t mode_set_state_byte(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a1 == 5) {
        uint32_t v = build_and_send_record_3(a0, a1, a2, a3);
        if (v != 0)
            return v;
        *(volatile uint8_t *)(uintptr_t)a0 = (uint8_t)3u;
        return 0;
    }
    if (a1 == 7) {
        uint32_t v = build_and_send_record_3(a0, a1, a2, a3);
        if (v != 0)
            return v;
        *(volatile uint8_t *)(uintptr_t)a0 = (uint8_t)3u;
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 2) =
            (uint16_t)(*(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 2)
                       | 0x00000001u);
        return 0;
    }
    if (a1 == 2) {
        *(volatile uint8_t *)(uintptr_t)a0 = (uint8_t)0u;
        return 0;
    }
    return 0x03FFFFF1u;
}
