/*
 * app_fn_082517DC -- S865 stock function at 0x082517dc.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the block at _frame + 968 is a real call buffer for
 * ext_08306678 and ext_0824079c. It allocates a 0x408
 * buffer through ext_083096b0 (0xFFFFFFFF on failure),
 * submits it through ext_082665c0, marks +1028 with 0x80
 * and logs the record's +16 byte; when that byte is zero
 * it builds a node through ext_08309830, fills it via
 * ext_08306678 into the frame block, logs the length and
 * registers the block through ext_0824079c, remarking
 * +1028 with 0x40. It finishes with the ext_081cb184 /
 * ext_0822b1f4 / ext_08309090 chain on the buffer and
 * returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822b1f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824079c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306678(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309090(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083096b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082517dc(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;

    uint32_t buf = ext_083096b0(0x408u, arg1, arg2, arg3);
    if (buf == 0)
        return 0xFFFFFFFFu;
    ext_082665c0(buf, 0, 0x408u, arg3);
    *(volatile uint32_t *)(uintptr_t)(buf + 1028) = 0x80u;
    uint32_t b16 = *(volatile uint8_t *)(uintptr_t)(rec + 16);
    ext_08309260(0x08339008u, 0x060AC1B9u, 1, b16);
    uint32_t c1 = 0x060AC1B9u, c2 = 1, c3 = b16;
    uint32_t b16b = *(volatile uint8_t *)(uintptr_t)(rec + 16);
    if (b16b == 0) {
        uint32_t w0 = *(volatile uint32_t *)(uintptr_t)rec;
        uint32_t w8 = *(volatile uint32_t *)(uintptr_t)(rec + 8);
        uint32_t node = ext_08309830(b16b, c1, c2, c3);
        *(uint32_t *)(_frame + 988) = 0;
        if (node != 0) {
            uint32_t len = ext_08306678(w8 + 1 + w0,
                (uint32_t)(uintptr_t)(_frame + 968) + 0x14u, 0x10u, c3);
            *(volatile uint16_t *)(uintptr_t)node = (uint16_t)len;
            ext_08309260(0x08339008u, 0x060AC202u, 1, len & 0xFFFFu);
            *(uint32_t *)(_frame + 976) = 0;
            *(uint32_t *)(_frame + 980) = 0;
            *(uint32_t *)(_frame + 968) = node;
            *(uint32_t *)(_frame + 972) = b16b;
            ext_0824079c(0, b16b, b16b, 0xFFFFu);
            c1 = b16b;
            c2 = b16b;
            c3 = 0x40u;
            *(volatile uint32_t *)(uintptr_t)(buf + 1028) = 0x40u;
        }
    } else {
        *(volatile uint32_t *)(uintptr_t)(buf + 1028) = 0x80u;
    }
    uint32_t v = ext_081cb184(buf, c1, c2, c3);
    *(volatile uint16_t *)(uintptr_t)(buf + 1024) = (uint16_t)v;
    ext_0822b1f4(buf, c1, c2, c3);
    ext_08309090(buf, c1, c2, c3);
    return 0;
}
