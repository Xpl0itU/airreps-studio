/*
 * boot_080084f0 — boot region, flash 0x080084f0, 52 bytes.
 * HAND-WRITTEN candidate (Task HN): fixed 16-byte word copy
 * (the loop runs until the destination has advanced 0x10).
 * Tranche 1 failed this only on the original's exit r2 (its
 * end pointer) under the old strict compare.
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>

__attribute__((section(".text.func_080084f0"), used))
void boot_080084f0(const uint32_t *src, uint32_t *dst)
{
    for (int i = 0; i < 4; i++)
        dst[i] = src[i];
}
