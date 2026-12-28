/*
 * app_fn_08212AAC -- S865 stock function at 0x08212aac.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The frame is retained: the render's
 * buffer at _frame + 960 is passed to three calls. The
 * spill slots at +1012.. are dead. The node pointer comes
 * from ext_082114b8, or from the cell at 0x1423300C when
 * that call fails or the entry object is null; a chain of
 * null checks on the node, its +4 field and the object's
 * +8 field gates a formatting sequence into the frame
 * buffer whose result feeds the final ext_08288c94 call.
 * Entry a1/a2/a3 are only forwarded to callees.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e4b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082114b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288c94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08212aac(uint32_t obj, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t ret;
    uint32_t node;
    if (obj == 0) {
        ret = 0;
        node = *(volatile uint32_t *)(uintptr_t)0x1423300Cu;
        if (node == 0)
            return 0;
    } else {
        ret = ext_082114b8(obj, arg1, arg2, arg3);
        node = ret;
        if (ret == 0) {
            node = *(volatile uint32_t *)(uintptr_t)0x1423300Cu;
            if (node == 0)
                return 0;
        }
    }
    if (obj == 0)
        return ret;
    uint32_t field = *(volatile uint32_t *)(uintptr_t)(node + 4);
    if (field == 0)
        return ret;
    uint32_t tail = *(volatile uint32_t *)(uintptr_t)(obj + 8);
    if (tail == 0)
        return 0;
    ret = ext_0820e4b2(tail, arg1, arg2, field);
    if (ret == 0)
        return 0;
    uint32_t tail2 = *(volatile uint32_t *)(uintptr_t)(obj + 8);
    uint32_t buf = (uint32_t)(uintptr_t)(_frame + 960);
    ext_083062e0(buf, 0x30u, 0x08310E78u, tail2);
    uint32_t field2 = *(volatile uint32_t *)(uintptr_t)(node + 4);
    uint32_t res = ext_0820e4b2(buf, 0x30u, 0x08310E78u, tail2);
    return ext_08288c94(field2, buf, res & 0xFFFFu, tail2);
}
