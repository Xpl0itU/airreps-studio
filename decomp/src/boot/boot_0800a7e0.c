/*
 * boot_0800a7e0 — boot-region function at 0x0800a7e0, promoted to C
 * (Task BY, 2026-12-14). Tier C-byte: compiled with gcc13 -Os
 * (see cbuild.json) the object is byte-identical to the
 * original extent; the build links this file's section in
 * place of the former .byte body. Byte-pass set: gcc13@-Os, gcc15@-Os.
 * Proof record: decomp/cwork/results-bootregion-by.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
__attribute__((section(".text.func_0800a7e0"), used))
int32_t boot_0800a7e0(uint32_t arg)
{
    register volatile uint32_t *blk __asm__ ("r2");
    register uint32_t v280 __asm__ ("r1");
    register uint32_t f __asm__ ("r3") = (uint8_t)arg;
    uint32_t sel = arg & 7u;
    if (sel == 2u) {
        blk = (volatile uint32_t *)0xA2020000u;
        v280 = blk[0x280 / 4];
        f &= 0x38u;
        v280 |= 0x100u;
        blk[0x280 / 4] = v280;
        if (f == 0x10u) {
            f = blk[0x288 / 4];
            f |= 1u;
            blk[0x288 / 4] = f;
        } else if (f == 0x18u) {
            f = blk[0x288 / 4];
            f |= 0x100u;
            blk[0x288 / 4] = f;
        } else if (f == 0x28u) {
            f = blk[0x288 / 4];
            f |= 0x10000u;
            blk[0x288 / 4] = f;
        }
    } else if (sel == 5u) {
        blk = (volatile uint32_t *)0xA2020000u;
        v280 = blk[0x280 / 4];
        f &= 0x38u;
        v280 |= 1u;
        blk[0x280 / 4] = v280;
        if (f == 0x10u) {
            f = blk[0x284 / 4];
            f |= 1u;
            blk[0x284 / 4] = f;
        } else if (f == 0x18u) {
            f = blk[0x284 / 4];
            f |= 0x100u;
            blk[0x284 / 4] = f;
        } else if (f == 0x28u) {
            f = blk[0x284 / 4];
            f |= 0x10000u;
            blk[0x284 / 4] = f;
        }
    }
    __asm__ ("" : "+r" (f));
    return 0;
}
