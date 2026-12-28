/*
 * init_pointer_table_slots__082ddf38 -- S865 stock function at 0x082ddf38.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render touches no frame slot, so no
 * frame is retained. Three derived pointers are stored
 * into eight slots of the table at 0x04025B98; the return
 * value is the entry a0, unchanged.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t init_pointer_table_slots__082ddf38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t base = 0x04025B98u;
    uint32_t p1 = base + 0x00000E9Cu;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 3740) = p1;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 3744) = p1;
    uint32_t p2 = base + 0x00000E94u;
    uint32_t q = base + 0x00000E04u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 3588) = p2;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 3664) = p2;
    uint32_t p3 = base + 0x00000E4Cu;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 3736) = q;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 3660) = q;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 3592) = p3;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 3732) = p3;
    return a0;
}
