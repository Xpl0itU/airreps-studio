/*
 * boot_08008b28 — boot region, flash 0x08008b28, 16 bytes.
 * HAND-WRITTEN candidate (Task HN): byte copy from src to
 * dst+1 (the destination register is pre-incremented on
 * every store), running until src reaches end; the entry
 * assumes src != end. Tranche 1 failed this only on register
 * allocation / stack residue under the old strict compare.
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>

__attribute__((section(".text.func_08008b28"), used))
void boot_08008b28(uint32_t unused, const uint8_t *src,
                   const uint8_t *end, uint8_t *dst)
{
    (void)unused;
    do {
        uint8_t b = *src++;
        *++dst = b;
    } while (src != end);
}
