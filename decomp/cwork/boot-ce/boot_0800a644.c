/*
 * boot_0800a644 — boot region, flash 0x0800A644, 280 bytes.
 * HAND candidate (Task CE): the original is a 22-case TBB
 * dispatch of register-field getters. Per-case pool-target
 * extraction (TBB table at 0x0800A64C, targets =
 * Align(PC,4)+4 + 2*table[i], each case body disassembled):
 *   cases 0-13, 18-21 read a word at base 0xA2020000 + offset
 *   cases 14-17       read a word at base 0xA2220000 + offset
 *   and extract a bit field; the default path (index 22..30)
 *   returns a byte from the table at 0x04015000 + index + 0x17E,
 *   and 0 for any higher index.
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
__attribute__((section(".text.func_0800a644"), used))
uint32_t boot_0800a644(uint32_t idx)
{
    const uint32_t *A = (const uint32_t *)0xA2020000u;
    const uint32_t *B = (const uint32_t *)0xA2220000u;
    switch (idx) {
    case 0:  return *(const uint32_t *)((const uint8_t *)A + 0x230) & 7u;
    case 1:  return (*(const uint32_t *)((const uint8_t *)A + 0x230) >> 8) & 7u;
    case 2:  return (*(const uint32_t *)((const uint8_t *)A + 0x230) >> 16) & 7u;
    case 3:  return (*(const uint32_t *)((const uint8_t *)A + 0x230) >> 24) & 7u;
    case 4:  return *(const uint32_t *)((const uint8_t *)A + 0x234) & 7u;
    case 5:  return (*(const uint32_t *)((const uint8_t *)A + 0x234) >> 8) & 3u;
    case 6:  return *(const uint32_t *)((const uint8_t *)A + 0x238) & 7u;
    case 7:  return (*(const uint32_t *)((const uint8_t *)A + 0x238) >> 8) & 7u;
    case 8:  return (*(const uint32_t *)((const uint8_t *)A + 0x238) >> 16) & 7u;
    case 9:  return (*(const uint32_t *)((const uint8_t *)A + 0x238) >> 24) & 7u;
    case 10: return *(const uint32_t *)((const uint8_t *)A + 0x240) & 1u;
    case 11: return (*(const uint32_t *)((const uint8_t *)A + 0x23C) >> 8) & 3u;
    case 12: return (*(const uint32_t *)((const uint8_t *)A + 0x23C) >> 16) & 3u;
    case 13: return (*(const uint32_t *)((const uint8_t *)A + 0x240) >> 8) & 1u;
    case 14: return *(const uint32_t *)((const uint8_t *)B + 0x204) & 1u;
    case 15: return *(const uint32_t *)((const uint8_t *)B + 0x200) & 3u;
    case 16: return (*(const uint32_t *)((const uint8_t *)B + 0x200) >> 8) & 3u;
    case 17: return (*(const uint32_t *)((const uint8_t *)B + 0x200) >> 16) & 3u;
    case 18: return *(const uint32_t *)((const uint8_t *)A + 0x304) & 3u;
    case 19: return (*(const uint32_t *)((const uint8_t *)A + 0x304) >> 8) & 3u;
    case 20: return (*(const uint32_t *)((const uint8_t *)A + 0x304) >> 16) & 3u;
    case 21: return (*(const uint32_t *)((const uint8_t *)A + 0x304) >> 24) & 3u;
    default: break;
    }
    if (idx - 22u <= 8u)
        return *(const uint8_t *)(0x04015000u + idx + 0x17Eu);
    return 0;
}
