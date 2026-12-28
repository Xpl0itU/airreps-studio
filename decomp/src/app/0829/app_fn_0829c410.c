/*
 * app_fn_0829C410 -- S865 stock function at 0x0829c410.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. Builds a record at the buffer
 * from ext_0829b5b2: a 1 tag at the offset in its first
 * halfword, fields copied from the table at 0x142422A4,
 * two bits merged into the +12 byte, the ext_082b98bc
 * result at +13, then ext_08309de0 / ext_082d11a0 submit
 * it. Null results from the two lookups return 0 (the
 * second after an ext_08309150 notification). Entry
 * a0/a1/a2 are overwritten before they are read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0829b5b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b16d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b98bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0829c410(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg0; (void)arg1; (void)arg2;
    uint32_t rec = ext_0829b5b2(0xFFu, 2, 0x24u, arg3);
    if (rec == 0)
        return 0;
    uint32_t node = ext_082b16d0(rec, 2, 0x24u, arg3);
    if (node == 0) {
        ext_08309150(rec, 2, 0x24u, arg3);
        return 0;
    }
    uint32_t len = *(volatile uint16_t *)(uintptr_t)rec;
    *(volatile uint8_t *)(uintptr_t)(rec + len) = 1;
    uint32_t out = rec + len;
    *(volatile uint16_t *)(uintptr_t)(out + 4) =
        *(volatile uint16_t *)(uintptr_t)(0x142422A4u + 235);
    *(volatile uint16_t *)(uintptr_t)(out + 6) =
        *(volatile uint16_t *)(uintptr_t)(0x142422A4u + 237);
    *(volatile uint8_t *)(uintptr_t)(out + 2) =
        *(volatile uint8_t *)(uintptr_t)(0x142422A4u + 240);
    *(volatile uint8_t *)(uintptr_t)(out + 1) =
        *(volatile uint8_t *)(uintptr_t)(0x142422A4u + 234);
    *(volatile uint8_t *)(uintptr_t)(out + 20) =
        *(volatile uint8_t *)(uintptr_t)(0x142422A4u + 239);
    *(volatile uint32_t *)(uintptr_t)(out + 8) = node;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)(out + 12);
    uint32_t src1 = (*(volatile uint8_t *)(uintptr_t)(0x14242404u + 10) >> 1) & 1u;
    b = (b & ~2u) | (src1 << 1);
    *(volatile uint8_t *)(uintptr_t)(out + 12) = (uint8_t)b;
    uint32_t src2 = *(volatile uint8_t *)(uintptr_t)(0x142422A4u + 125);
    *(volatile uint32_t *)(uintptr_t)(out + 24) = 0;
    *(volatile uint32_t *)(uintptr_t)(out + 28) = 0;
    b = (b & ~1u) | (src2 & 1u);
    *(volatile uint8_t *)(uintptr_t)(out + 12) = (uint8_t)b;
    uint32_t v = (uint32_t)(int32_t)*(volatile int8_t *)(uintptr_t)(0x142422A4u + 128);
    uint32_t res = ext_082b98bc(v, src2, b, 0x142422A4u);
    *(volatile uint8_t *)(uintptr_t)(out + 13) = (uint8_t)res;
    ext_08309de0(out + 0xEu, node + 0x14u, 6, 0x142422A4u);
    ext_082d11a0(rec, 0, 6, 0x142422A4u);
    return 1;
}
