/*
 * stride_record_fields_fill__082454dc -- S865 stock function at 0x082454DC.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render walks a cursor
 * from a0 + 0xAA to a0 + 0x54E in steps of 0x18C; the
 * fourth argument of its calls is whatever the preceding
 * block left in that register (x3 below: the gate byte at
 * entry, then the byte loaded from cursor - 7 at the end
 * of each pass). Proof is the fw-opt adjudication of this
 * source (see RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082454c8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t stride_record_fields_fill__082454dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a3;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)(0x1423A680u + 27u);
    if (b == 0)
        return a0;
    uint32_t x3 = b;
    uint32_t cur = a0 + 0xAAu;
    uint32_t end = a0 + 0x54Eu;
    while (cur != end) {
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)cur - 2) = 0u;
        ext_082454c8(cur, 0x80u, a2, x3);
        ext_082454c8(cur + 0x80u, 0x100u, a2, x3);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)cur + 128) = 1u;
        uint32_t t1 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)cur - 8);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)cur + 130)
            = (uint8_t)t1;
        uint32_t t2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)cur - 7);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)cur + 129) = 0u;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)cur + 131)
            = (uint8_t)t2;
        x3 = t2;
        cur += 0x18Cu;
    }
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 17) = 0u;
    ext_082454c8(a0 + 0x1Eu, 0x40u, a2, x3);
    return ext_082454c8(a0 + 0x5Eu, 0x40u, a2, x3);
}
