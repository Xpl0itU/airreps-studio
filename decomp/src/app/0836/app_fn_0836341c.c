/*
 * app_fn_0836341C -- S865 stock function at 0x0836341c.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * A conditional-swap permutation network over
 * five bit lanes, followed by a small arithmetic
 * tail. The lanes are tracked explicitly (A..F)
 * in the render's own swap order; each stage
 * rotates three lanes when its control bit in
 * the combined word is set.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0836341c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    const uint32_t tbase = 0x1424603Cu;
    uint32_t h8 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)tbase + 8);
    uint32_t b10 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)tbase + 10);
    uint32_t b12 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)tbase + 12);
    uint32_t b11 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)tbase + 11);
    uint32_t x = ((a1 >> 7) & 0x1FFu) ^ h8;
    uint32_t c = (b10 ^ (a1 >> 21)) + (a1 >> 2);
    uint32_t z = ((a1 >> 16) & 0x1Fu) ^ b12;
    if (a1 & 2u) z = z ^ 0x1Fu;
    c = c & 0x1Fu;
    uint32_t comb = x | (z << 9);
    uint32_t F = b11 ^ c;
    uint32_t A = F & 2u;
    uint32_t B = F & 4u;
    uint32_t C = F & 1u;
    uint32_t E = F & 8u;
    uint32_t D = 0;
    if (comb & 0x2000u) { D = A; A = B; B = D; }
    if (comb & 0x1000u) { D = C; C = E; E = D; }
    if (comb & 0x800u) { D = A; A = E; E = D; }
    if (comb & 0x400u) { D = B; }
    F = F & 0x10u;
    if (comb & 0x400u) { B = F; F = D; }
    if (comb & 0x200u) { D = C; C = E; E = D; }
    if (comb & 0x100u) { D = A; A = F; F = D; }
    if (comb & 0x80u) { D = E; E = F; F = D; }
    if (comb & 0x40u) { D = C; C = B; B = D; }
    if (comb & 0x20u) { D = A; A = E; E = D; }
    if (comb & 0x10u) { D = C; C = F; F = D; }
    if (comb & 0x08u) { D = E; E = F; F = D; }
    if (comb & 0x04u) { D = A; A = B; B = D; }
    if (comb & 0x02u) { D = B; B = E; E = D; }
    if (comb & 1u) { uint32_t tmp = C; C = A; A = tmp; }
    uint32_t mask = (C != 0) ? 1u : 0u;
    if (A != 0) mask |= 2u;
    if (B != 0) mask |= 4u;
    if (E != 0) mask |= 8u;
    if (F != 0) mask |= 0x10u;
    uint32_t total = ((a1 << 4) & 0x20u) + ((a1 >> 7) << 4)
        + *(volatile uint8_t *)((uint8_t *)(uintptr_t)tbase + 13) + mask;
    uint32_t b93 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)tbase + 93);
    *(volatile uint32_t *)(uintptr_t)tbase = total;
    uint32_t rem = (total - 0x4Fu * (total / 0x4Fu)) << 1;
    if (rem > 0x4Fu) rem = rem - 0x4Fu;
    if (b93 != 0) {
        uint32_t byte = *(volatile uint8_t *)(
            (uint8_t *)(uintptr_t)(a0 + (rem >> 3)) + 38);
        uint32_t sh = byte >> (rem & 7u);
        if ((sh & 1u) == 0) {
            uint32_t r = total - b93 * (total / b93);
            rem = *(volatile uint8_t *)(
                (uint8_t *)(uintptr_t)(tbase + r) + 14);
        }
    }
    return rem & 0xFFu;
}
