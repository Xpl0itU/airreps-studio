/*
 * boot_080032d4 — boot-region function at 0x080032d4, promoted to C
 * (Task BY, 2026-12-14). Tier C-semantic: the Unicorn seeded
 * differential against the original extent passes
 * (8 seeded input cases (16 skipped): registers + memory writes identical), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Proof record: decomp/cwork/results-bootregion-by.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
__attribute__((section(".text.func_080032d4"), used))
uint32_t boot_080032d4(const uint8_t *p, uint32_t len, uint32_t seed)
{
    const uint32_t *tab = (const uint32_t *)0x04005B6Cu;
    const uint8_t *end = p + len;
    uint32_t crc = ~seed;
    while (p != end) {
        crc = tab[(crc ^ *p++) & 0xffu] ^ (crc >> 8);
    }
    return ~crc;
}
