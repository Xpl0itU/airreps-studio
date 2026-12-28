/*
 * app_fn_08301E64 -- S865 stock function at 0x08301e64.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. A register-block reset: it
 * zeroes the words at 0x142477A0, 0x142477F0, 0x1424779C,
 * 0x14247748, 0x142477A4, 0x142477A8, 0x14247798,
 * 0x142477EC, 0x142477E8, 0x14247744 and 0x14247740,
 * sets the word at 0x142477AC to 1, then runs
 * ext_08302b78 on (0x142477D8, 0x142477B0, 0xA) and on
 * (0x14247788, 0x1424774C, 0xF), returning the second
 * result. Entry arguments are never read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302b78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08301e64(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg0; (void)arg1; (void)arg2; (void)arg3;
    *(volatile uint32_t *)(uintptr_t)0x142477A0u = 0;
    *(volatile uint32_t *)(uintptr_t)0x142477F0u = 0;
    *(volatile uint32_t *)(uintptr_t)0x142477ACu = 1;
    *(volatile uint32_t *)(uintptr_t)0x1424779Cu = 0;
    *(volatile uint32_t *)(uintptr_t)0x14247748u = 0;
    *(volatile uint32_t *)(uintptr_t)0x142477A4u = 0;
    *(volatile uint32_t *)(uintptr_t)0x142477A8u = 0;
    *(volatile uint32_t *)(uintptr_t)0x14247798u = 0;
    *(volatile uint32_t *)(uintptr_t)0x142477ECu = 0;
    *(volatile uint32_t *)(uintptr_t)0x142477E8u = 0;
    *(volatile uint32_t *)(uintptr_t)0x14247744u = 0;
    *(volatile uint32_t *)(uintptr_t)0x14247740u = 0;
    ext_08302b78(0x142477D8u, 0x142477B0u, 0xAu, 0);
    return ext_08302b78(0x14247788u, 0x1424774Cu, 0xFu, 0);
}
