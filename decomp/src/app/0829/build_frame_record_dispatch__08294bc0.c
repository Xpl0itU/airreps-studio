/*
 * build_frame_record_dispatch__08294bc0 -- S865 stock function at 0x08294bc0.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record at frame + 976
 * is built in place and its address is passed to all
 * three callees. The return value is the last callee's
 * result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08284044(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t build_frame_record_dispatch__08294bc0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t rec = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    ext_082665c0(rec, 0u, 0x00000010u, a3);
    *(volatile uint32_t *)(_frame + 988) = 0x08294C05u;
    *(volatile uint32_t *)(_frame + 996) = 0x0832E230u;
    *(volatile uint32_t *)(_frame + 1000) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 36);
    *(volatile uint16_t *)(_frame + 992) = (uint16_t)0x00000007u;
    *(volatile uint32_t *)(_frame + 1004) = a0;
    ext_08283798(rec, a1, 0x00000006u, 0x00000007u);
    return ext_08284044(rec, a1, 0x00000006u, 0x00000007u);
}
