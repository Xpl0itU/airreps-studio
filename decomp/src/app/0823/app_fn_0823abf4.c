/*
 * app_fn_0823ABF4 -- S865 stock function at 0x0823ABF4.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render scans the byte
 * table whose address is loaded from 0x14239D08, in
 * 0x12-byte steps, for a byte equal to a0; a 0xFF byte (or
 * a null table) ends the scan with the report call and a
 * 0 return, a match returns the entry address. Proof is
 * the fw-opt adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823abf4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t tbl = *(volatile uint32_t *)(uintptr_t)0x14239D08u;
    for (uint32_t i = 0;; i++) {
        if (tbl == 0)
            break;
        uint32_t b = *(volatile uint8_t *)(uintptr_t)(tbl + 0x12u * i);
        if (b == a0)
            return tbl + 0x12u * i;
        if (b == 0xFFu)
            break;
    }
    ext_0830a300(0x083392C4u, 0x0609CF30u, 1u, a0);
    return 0u;
}
