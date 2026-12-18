/*
 * app_fn_082779e0 - S865 CM4 image, flash 0x082779E0.
 *
 * Converted from assembly to C under the no-assembly rule
 * (maintainer, 2026-12-14): accepted on behavioural equivalence
 * on the differential runner, not byte identity.
 *
 * Proof (Task DN, 2026-12-15; runner
 * decomp/cwork/tools/verify_dn.py, results
 * decomp/cwork/adjudication-dn.json):
 * hand translation from the listing (packed frame struct + C99 VLA of exactly (3*count+8) & ~7, the listing's own bound); 128-case VMA differential: every comparable case identical except r0 = the function's own alloca frame address, offset by a constant frame delta (+4) in all 109 coverage cases - the frame-address caveat class; block coverage 4/4.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);

struct __attribute__((packed)) hdr_082779e0 {
    uint32_t unused0;   /* +0x00 */
    uint32_t result;    /* +0x04 */
    uint16_t tag;       /* +0x08 */
    uint8_t len;        /* +0x0a */
    uint32_t buf;       /* +0x0b (unaligned store in the original) */
    uint8_t unused1[5]; /* +0x0f..+0x13 */
};

uint32_t app_fn_082779e0(uint32_t a0, uint32_t a1)
{
    const uint32_t *src = (const uint32_t *)(uintptr_t)a0;
    uint32_t count = a1;
    uint16_t count16 = (uint16_t)count;
    struct hdr_082779e0 hdr;
    uint8_t buf[(3u * count + 8u) & 0x7f8u];

    hdr.tag = 0x0c3a;
    hdr.buf = (uint32_t)(uintptr_t)buf;
    hdr.len = (uint8_t)(3u * count + 1u);
    buf[0] = (uint8_t)count;
    uint32_t i = 0;
    while (i < (uint32_t)count16) {
        uint32_t w = src[i];
        buf[1 + 3 * i] = (uint8_t)w;
        buf[2 + 3 * i] = (uint8_t)(w >> 8);
        buf[3 + 3 * i] = (uint8_t)(w >> 16);
        i++;
    }
    ext_082832d0(a0, i, i, (uint32_t)(uintptr_t)(buf + 4 + 3 * i));
    ext_081fc2e4(0x0830f803u, 0x06046f4au, 1u, count);
    hdr.result = ext_0826bfb0(
        (uint32_t)(uintptr_t)((uint8_t *)&hdr + 8), 0u, 0x08276c1du, 0u);
    ext_082832ec(hdr.result, 0u, 0u, 0u);
    return hdr.result;
}
