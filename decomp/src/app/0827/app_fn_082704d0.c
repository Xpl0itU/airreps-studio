/*
 * app_fn_082704D0 -- S865 stock function at 0x082704d0.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record at frame + 984
 * is built in place and its address (frame + 988) is
 * passed to both callees. The return value is the second
 * callee's result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283fe4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082704d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint32_t *)(_frame + 996) = 0x082705BDu;
    uint32_t tag, name;
    if (a2 == 0) {
        name = 0x0832C294u;
        tag = 0x00000007u;
    } else {
        name = 0x0832C29Bu;
        tag = 0x0000000Au;
    }
    *(volatile uint32_t *)(_frame + 1004) = name;
    *(volatile uint32_t *)(_frame + 1012) = a0;
    *(volatile uint16_t *)(_frame + 1000) = (uint16_t)tag;
    uint32_t rec = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    ext_08283798(rec, a1, 0x00000006u, tag);
    return ext_08283fe4(rec, a1, 0x00000006u, tag);
}
