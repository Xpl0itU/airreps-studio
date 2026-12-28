/*
 * app_fn_08243FE0 -- S865 stock function at 0x08243fe0.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render copies the 16-byte table at
 * 0x0830ABEC into its frame and returns the entry indexed
 * by a0, or 0xF when a0 exceeds 15; the copy is stack
 * traffic whose only observable effect is the returned
 * byte, transcribed here as a local table copy. Entry
 * a1/a2/a3 are never read with effect.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08243fe0(uint32_t index, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2; (void)arg3;
    uint8_t table[16];
    for (int i = 0; i < 16; i++)
        table[i] = *(volatile uint8_t *)(uintptr_t)(0x0830ABECu + (uint32_t)i);
    if (index > 0xFu)
        return 0xFu;
    return table[index];
}
