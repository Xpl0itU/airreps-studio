/*
 * app_fn_081CF944 -- S865 stock function at 0x081cf944.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead
 * (the +1004 slot is a plain local: the frame address
 * never escapes), so no frame is retained. A guarded
 * record update: null record/handle or zero +172/+176
 * words return 0xFFFFFF88. It stores a2 at +4 and a3 at
 * +186, runs ext_081cf810, marks the +176 pointer's +10
 * byte 0xAF and submits through ext_08309810; when the
 * +193 byte exceeds the handle + 0xC1 pointer it re-marks
 * 0x9F and resubmits, otherwise it runs ext_081ced78 and
 * re-marks on a zero result. Returns the entry handle.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ced78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cf810(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309810(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081cf944(uint32_t arg0, uint32_t rec, uint32_t arg2, uint32_t arg3)
{
    if (arg0 == 0 || rec == 0 ||
        *(volatile uint32_t *)(uintptr_t)(rec + 176) == 0 ||
        *(volatile uint32_t *)(uintptr_t)(rec + 172) == 0)
        return ~0x77u;
    *(volatile uint32_t *)(uintptr_t)(rec + 4) = arg2;
    *(volatile uint16_t *)(uintptr_t)(rec + 186) = (uint16_t)arg3;
    ext_081cf810(arg0, rec, arg2, arg3);
    uint32_t p = rec + 0xC1u;
    uint32_t tgt = *(volatile uint32_t *)(uintptr_t)(rec + 176);
    *(volatile uint8_t *)(uintptr_t)(tgt + 10) = 0xAFu;
    ext_08309810(rec, p, 0xAFu, tgt);
    uint32_t byte = *(volatile uint8_t *)(uintptr_t)(rec + 193);
    int remark;
    if (byte > p) {
        remark = 1;
    } else {
        uint32_t diff = (byte - p) & 0xFFu;
        remark = (ext_081ced78(p, p, 0xAFu, diff) == 0);
    }
    if (remark) {
        uint32_t t2 = *(volatile uint32_t *)(uintptr_t)(rec + 176);
        *(volatile uint8_t *)(uintptr_t)(t2 + 10) = 0x9Fu;
        ext_08309810(rec, p, 0x9Fu, t2);
    }
    return arg0;
}
