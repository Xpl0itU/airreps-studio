/*
 * build_record_call_packet_fill__082883bc -- S865 stock function at 0x082883bc.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is a working buffer: a descriptor is
 * built at _frame + 992 and passed to ext_08279960
 * by pointer, so the frame and its stores stay.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08279960(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t build_record_call_packet_fill__082883bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    if (a0 == 0)
        ext_081fc7fc(0u, 0x060E1E7Au + 0x58u, 0x060E1E7Au, 0xABu);
    *(volatile uint8_t *)(_frame + 992) = 0x18u;
    *(volatile uint8_t *)(_frame + 993) = (uint8_t)a1;
    *(volatile uint16_t *)(_frame + 994) = (uint16_t)a3;
    *(volatile uint32_t *)(_frame + 996) = a2;
    return ext_08279960(a0, (uint32_t)(uintptr_t)(_frame + 992), 0u, 0x18u);
}
