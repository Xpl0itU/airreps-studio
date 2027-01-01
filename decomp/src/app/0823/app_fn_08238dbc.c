/*
 * app_fn_08238DBC -- S865 stock function at 0x08238DBC.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render fills the record
 * at a1 from the one at a0, writing several fields twice
 * (the second write wins, both are kept here in order),
 * and its division is its own conditional expression
 * (divisor zero yields zero). Proof is the fw-opt
 * adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d7880(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d7a14(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08238dbc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    *(volatile uint32_t *)(uintptr_t)a1 = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4) = 4u;
    uint32_t w36 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 36);
    if (w36 == 0)
        ext_081d7a14(2u, a1 + 0x10u, 0u, w36);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 16) = 0xCu;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 80) = 0u;
    uint32_t b52 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 52);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 213) = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 84)
        = b52 == 0 ? 0x100u : 0x104u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 188) = 2u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 196) = 0xBB80u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 208) = 0x30200u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 88) = 1u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 192) = 0x106u;
    uint32_t h44 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 44);
    uint32_t prod = h44 * 0x3E8u;
    uint32_t w40 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 40);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 211)
        = (uint8_t)(w40 ? (prod / w40) : 0u);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 196)
        = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 40);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 208)
        = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 44);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 210)
        = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 46);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 188)
        = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 48);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 16)
        = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 88)
        = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 20)
        = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 12);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 92)
        = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 16);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 24)
        = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 20);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 96)
        = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 24);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 28)
        = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 28);
    uint32_t w32 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 32);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 100) = w32;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 32) = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 36) = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 40) = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 44) = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 104) = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 108) = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 112) = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 116) = 0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 212) = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 228) = 1u;
    /* OZ P1-L6 fix (ASM-AUDIT-P1K5 §2.7): stock's
     * linked-record exit tail-calls the copy routine
     * 0x81d7880 (pop.w, b.w @0x08238e84) with r0 = the
     * link word, r1 = a1 + 0x10, r2 = the word at
     * a0 + 32, r3 = the entry a3 (stock never reloads
     * r3; the strd r3, r3 stores carry it); the twin
     * returned the link word. The copy routine reads
     * r0/r1. */
    if (w36 != 0)
        return ext_081d7880(w36, a1 + 0x10u, w32, a3);
    return *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 36);
}
