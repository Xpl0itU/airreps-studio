/*
 * boot_0800a644 — boot-region function at 0x0800A644, promoted to C
 * (Task CE, 2026-12-14). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (219 cases (0 skipped): selector sweep 0..40 x3 seeds + standard families; AAPCS registers + non-stack memory identical; coverage 22/22 TBB case entries + default path), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: hand-written candidate from per-case TBB
 * pool-target extraction (decomp/cwork/tools/boot_ce_a644.py):
 * the TBB table at 0x0800A64C decodes to 22 case entries
 * (targets Align(PC,4)+4 + 2*table[i]); cases 0-13 and 18-21
 * read base 0xA2020000, cases 14-17 read base 0xA2220000, each
 * extracting a bit field from the word at base+offset; the
 * default path (index 22..30) returns the byte at
 * 0x04015000 + index + 0x17E and 0 above that.
 * Proof record: decomp/cwork/results-bootregion-ce.json;
 * ledger: decomp/ledger-bootregion.json.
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
