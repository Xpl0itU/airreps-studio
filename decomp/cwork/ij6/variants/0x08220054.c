/*
 * app_fn_08220054 -- S865 stock function at 0x08220054.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the byte-unpack stores into _frame + 968..+992 are part
 * of the shipped behaviour. It probes up to 4 table
 * entries (base 0x142347A0, stride 0xC) through
 * ext_0820c214 until one fails, then unpacks the record
 * bytes +0..+5 into the frame words, stores the probe
 * count at +992, logs through ext_08309260 with the last
 * entry pointer and returns it.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08220054(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;

    uint32_t entry = 0;
    uint32_t i = 0;
    while (i != 4u) {
        entry = 0xCu * i + 0x142347A0u;
        if (ext_0820c214(rec, entry, 6, arg3) == 0)
            break;
        i += 1;
    }
    *(uint32_t *)(_frame + 988) = *(volatile uint8_t *)(uintptr_t)(rec + 5);
    *(uint32_t *)(_frame + 984) = *(volatile uint8_t *)(uintptr_t)(rec + 4);
    *(uint32_t *)(_frame + 980) = *(volatile uint8_t *)(uintptr_t)(rec + 3);
    *(uint32_t *)(_frame + 976) = *(volatile uint8_t *)(uintptr_t)(rec + 2);
    *(uint32_t *)(_frame + 972) = *(volatile uint8_t *)(uintptr_t)(rec + 1);
    *(uint32_t *)(_frame + 968) = *(volatile uint8_t *)(uintptr_t)rec;
    *(uint32_t *)(_frame + 992) = i;
    ext_08309260(0x08338C88u, 0x060832A3u, 8, entry);
    return entry;
}
