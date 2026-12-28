/*
 * ring_buffer_push_word__083445d8 -- S865 stock function at 0x083445d8.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's IT arm on
 * (0 - (cnt + 1)) never executes for a byte count (the
 * negation's sign is always set), so the next index is
 * plainly (cnt + 1) & 0x1F, as the flags flow.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ring_buffer_push_word__083445d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    if (a0 == 0)
        return 0xFFFFFFFFu;
    uint32_t cnt = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
    uint32_t nxt = (cnt + 1u) & 0x1Fu;
    uint32_t v = *(volatile uint8_t *)(uintptr_t)a0;
    if (v == nxt)
        return 0xFFFFFFFEu;
    uint32_t slot = a0 + (cnt << 2);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)slot + 4) = a1;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1) = (uint8_t)nxt;
    return nxt;
}
