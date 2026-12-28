/*
 * app_fn_082990E8 -- S865 stock function at 0x082990e8.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. A straight-line hardware
 * bring-up sequence: ext_083093c0 / ext_08309c10 register
 * writes, read-modify-write bit updates on 0xB1000080 and
 * 0xB0010150, a poll loop on ext_0830a1a0, and two result
 * words latched to 0x14241B14 / 0x14241B18. All entry
 * parameters are overwritten before they are read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd1ae(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083093c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309c10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a130(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a1a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082990e8(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg0; (void)arg1; (void)arg2; (void)arg3;
    ext_083093c0(0x46u, 7, 0, 0xA0u);
    ext_083093c0(0x41u, 7, 6, 1);
    ext_083093c0(0x41u, 5, 4, 2);
    ext_08309c10(0x53u, 1, 4, 2);
    ext_08309c10(0x3Bu, 1, 4, 2);
    *(volatile uint32_t *)(uintptr_t)0xB1000080u |= 0x00200000u;
    *(volatile uint32_t *)(uintptr_t)0xB1000080u &= ~0x00100000u;
    *(volatile uint32_t *)(uintptr_t)0xB1000080u &= ~0x00080000u;
    *(volatile uint32_t *)(uintptr_t)(0xB0010000u + 352) &= ~0x80000000u;
    ext_083093c0(0x47u, 1, 1, 0);
    ext_083093c0(0x3Du, 3, 3, 1);
    ext_083093c0(0x3Du, 2, 2, 0);
    ext_083093c0(0x3Du, 6, 6, 0);
    ext_083093c0(0x3Eu, 5, 5, 1);
    ext_083093c0(0x43u, 1, 1, 1);
    ext_083093c0(0x00u, 4, 4, 1);
    ext_083093c0(0x00u, 5, 5, 1);
    ext_081fd1ae(0x64u, 5, 5, 1);
    ext_083093c0(0x47u, 0, 0, 1);
    while (ext_0830a1a0(0x4Cu, 1, 1, 1) == 0)
        ;
    ext_083093c0(0x3Du, 3, 3, 0);
    ext_083093c0(0x3Eu, 5, 5, 0);
    ext_083093c0(0x43u, 1, 1, 0);
    ext_083093c0(0x47u, 0, 0, 0);
    ext_083093c0(0x00u, 4, 4, 0);
    ext_083093c0(0x00u, 5, 5, 0);
    *(volatile uint32_t *)(uintptr_t)0x14241B14u =
        ext_0830a1a0(0x44u, 5, 0, 0);
    ext_0830a1a0(0x51u, 1, 0, 0);
    ext_083093c0(0x3Fu, 6, 6, 1);
    uint32_t latch = *(volatile uint8_t *)(uintptr_t)0x14241B14u;
    ext_083093c0(0x3Fu, 5, 0, latch);
    uint32_t res = ext_0830a130(0x4Du, 5, 0, latch);
    *(volatile uint32_t *)(uintptr_t)0x14241B18u = res;
    return res;
}
