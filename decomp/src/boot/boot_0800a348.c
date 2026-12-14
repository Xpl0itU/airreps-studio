/*
 * boot_0800a348 — boot-region function at 0x0800a348, promoted to C
 * (Task BY, 2026-12-14). Tier C-byte: compiled with gcc13 -Os
 * (see cbuild.json) the object is byte-identical to the
 * original extent; the build links this file's section in
 * place of the former .byte body. Byte-pass set: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1.
 * Proof record: decomp/cwork/results-bootregion-by.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
__attribute__((section(".text.func_0800a348"), used))
uint32_t boot_0800a348(void)
{
    uint32_t v;
    __asm volatile ("mrs %0, basepri_max" : "=r" (v));
    if (v != 0x10u) {
        __asm volatile ("msr basepri, %0" :: "r" (0x10u) : "memory");
        __asm volatile ("dmb sy" ::: "memory");
        __asm volatile ("isb sy" ::: "memory");
    }
    return v;
}
