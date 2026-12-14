/*
 * boot_08008624 — boot-region function at 0x08008624, promoted to C
 * (Task BY, 2026-12-14). Tier C-byte: compiled with gcc13 -Os
 * (see cbuild.json) the object is byte-identical to the
 * original extent; the build links this file's section in
 * place of the former .byte body. Byte-pass set: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1.
 * Proof record: decomp/cwork/results-bootregion-by.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
__attribute__((section(".text.func_08008624"), used))
int32_t boot_08008624(uint32_t *out)
{
    register uint32_t t __asm__ ("r3");
    if (out == 0)
        return -1;
    t = 0xA00210C0u;
    __asm__ ("" : "+r" (t));
    t = *(volatile uint32_t *)(uintptr_t)t;
    out[0] = t;
    t = 0xA00210D0u;
    __asm__ ("" : "+r" (t));
    t = *(volatile uint32_t *)(uintptr_t)t;
    out[1] = t;
    t = 0xA00210E0u;
    __asm__ ("" : "+r" (t));
    t = *(volatile uint32_t *)(uintptr_t)t;
    out[2] = t;
    t = 0xA00210F0u;
    __asm__ ("" : "+r" (t));
    t = *(volatile uint32_t *)(uintptr_t)t;
    out[3] = t;
    return 0;
}
