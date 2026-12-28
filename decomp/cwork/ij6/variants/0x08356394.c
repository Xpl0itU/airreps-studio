/*
 * app_fn_08356394 -- S865 stock function at 0x08356394.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. A record state handler: when
 * the +16 halfword is set, or the +3 byte has none of the
 * 0xD bits, it first runs ext_0834aa1a on the +52 word.
 * A zero outcome (or the direct entry path) decrements a
 * nonzero +14 byte and returns. Otherwise it derives a
 * code (4 when the +14 byte is zero, else 2 or 3 by the
 * +3 byte's 0x5 bits), copies the +14 byte into the +40
 * pointer's +10 byte and submits the +48 word and the
 * record through ext_08361e94 / ext_083561b8, returning
 * the last result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834aa1a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083561b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08361e94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08356394(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg3;
    uint32_t w1 = *(volatile uint32_t *)(uintptr_t)(0xB0010000u + 260);
    uint32_t hw = *(volatile uint16_t *)(uintptr_t)(rec + 16);
    uint32_t ret = rec;
    int submit = 0;
    uint32_t code = 4;
    if (hw != 0 ||
        (*(volatile uint8_t *)(uintptr_t)(rec + 3) & 0xDu) == 0xDu) {
        uint32_t v = ext_0834aa1a(*(volatile uint32_t *)(uintptr_t)(rec + 52),
                                  w1, arg2, hw);
        ret = v;
        if (v != 0) {
            if (*(volatile uint8_t *)(uintptr_t)(rec + 14) == 1) {
                *(volatile uint8_t *)(uintptr_t)(rec + 14) = 0;
            } else {
                uint32_t m = *(volatile uint8_t *)(uintptr_t)(rec + 3) & 5u;
                code = (m == 0) ? 2u : 3u;
            }
            submit = 1;
        }
    }
    if (!submit) {
        uint32_t b14 = *(volatile uint8_t *)(uintptr_t)(rec + 14);
        if (b14 > 1u) {
            *(volatile uint8_t *)(uintptr_t)(rec + 14) = (uint8_t)(b14 - 1);
            return ret;
        }
        if (b14 == 0)
            return ret;
        *(volatile uint8_t *)(uintptr_t)(rec + 14) = 0;
    }
    uint32_t tgt = *(volatile uint32_t *)(uintptr_t)(rec + 40);
    *(volatile uint8_t *)(uintptr_t)(tgt + 10) =
        *(volatile uint8_t *)(uintptr_t)(rec + 14);
    ext_08361e94(*(volatile uint32_t *)(uintptr_t)(rec + 48), 0, tgt, code);
    return ext_083561b8(rec, 0, tgt, code);
}
