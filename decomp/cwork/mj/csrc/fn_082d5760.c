/*
 * app_fn_082D5760 -- S865 stock function at 0x082d5760.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The body is a straight-line
 * sequence of byte stores into the region at 0x04025B98,
 * transcribed in the render's exact store order (its
 * base-plus-offset addressing resolved to offsets), and
 * returns 1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d5760(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    uint8_t *B = (uint8_t *)(uintptr_t)0x04025B98u;
    *(volatile uint8_t *)(B + 0x103B) = 0u;
    *(volatile uint8_t *)(B + 0x103C) = 0u;
    *(volatile uint8_t *)(B + 0x103D) = 0u;
    *(volatile uint8_t *)(B + 0x103E) = 0u;
    *(volatile uint8_t *)(B + 0x1040) = 0u;
    *(volatile uint8_t *)(B + 0x1041) = 0u;
    *(volatile uint8_t *)(B + 0x1042) = 0u;
    *(volatile uint8_t *)(B + 0x103F) = 0u;
    *(volatile uint8_t *)(B + 0x1044) = 0xFFu;
    *(volatile uint8_t *)(B + 0x1045) = 0xFFu;
    *(volatile uint8_t *)(B + 0x1043) = 0xFFu;
    *(volatile uint8_t *)(B + 0x1046) = 0x7Fu;
    *(volatile uint8_t *)(B + 0x1048) = 0u;
    *(volatile uint8_t *)(B + 0x1049) = 0u;
    *(volatile uint8_t *)(B + 0x104A) = 0u;
    *(volatile uint8_t *)(B + 0x1047) = 0u;
    *(volatile uint8_t *)(B + 0x1058) = 0u;
    *(volatile uint8_t *)(B + 0x1057) = 1u;
    *(volatile uint8_t *)(B + 0x106D) = 0u;
    *(volatile uint8_t *)(B + 0x106E) = 0u;
    *(volatile uint8_t *)(B + 0x106F) = 0u;
    *(volatile uint8_t *)(B + 0x1070) = 0u;
    *(volatile uint8_t *)(B + 0x1081) = 1u;
    *(volatile uint8_t *)(B + 0x1082) = 0u;
    return 1;
}
