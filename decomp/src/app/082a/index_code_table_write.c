/*
 * index_code_table_write -- S865 stock function at 0x082aeb40.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's switch is transcribed directly;
 * indices above 4 return the render's constant
 * 0x0832E881 without touching the output.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 *
 * Task OI (2026-12-31): the out-of-range exit is a tail
 * branch, not a return of the constant: stock loads
 * r0 = 0x0832E881, r1 = 0x0832F9D8, r2 = 0xED and branches
 * (b.w) to 0x08267dd4, with r3 = entry a3 (untouched on
 * that arm). The render returned the constant instead;
 * restored here (NX-OA §3).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t index_code_table_write(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    uint32_t val;
    switch (a0) {
    case 0: val = 0x00000013u; break;
    case 1: val = 0x0000001Du; break;
    case 2: val = 0x00000012u; break;
    case 3: val = 0x00000010u; break;
    case 4: val = 0x00000015u; break;
    default: return ext_08267dd4(0x0832E881u, 0x0832F9D8u, 0xEDu, a3);
    }
    *(volatile uint8_t *)(uintptr_t)a1 = (uint8_t)val;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 1) = (uint8_t)0u;
    return a0;
}
