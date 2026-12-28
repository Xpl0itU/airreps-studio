/*
 * hw_timestamp_read_add__0835e978 -- S865 stock function at 0x0835e978.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The head loop is the
 * render's stability poll: it re-reads the word at
 * M + 268 until two consecutive reads agree. The ITTT
 * arms are the single (v > 0x9C3) test.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t hw_timestamp_read_add__0835e978(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    const uint32_t M = 0xB0010000u;
    uint32_t w1, h;
    do {
        w1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)M + 268);
        h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)M + 272);
    } while (*(volatile uint32_t *)((uint8_t *)(uintptr_t)M + 268) != w1);
    uint32_t base = w1;
    uint32_t v = (a0 + (h & 0xFFFFu)) & 0xFFFFu;
    if (v > 0x9C3u) {
        v = (v - 0x9C4u) & 0xFFFFu;
        base += 4u;
    }
    if (a1 != 0) {
        *(volatile uint32_t *)(uintptr_t)a1 = base;
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 4) = (uint16_t)v;
    }
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)M + 804) = base;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)M + 808) = v;
    return v;
}
