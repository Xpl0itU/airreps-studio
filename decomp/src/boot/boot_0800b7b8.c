/*
 * boot_0800b7b8 — boot-region function at 0x0800b7b8, promoted to C
 * (Task BY, 2026-12-14). Tier C-byte: compiled with gcc13 -Os
 * (see cbuild.json) the object is byte-identical to the
 * original extent; the build links this file's section in
 * place of the former .byte body. Byte-pass set: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1.
 * Proof record: decomp/cwork/results-bootregion-by.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
__attribute__((section(".text.func_0800b7b8"), used))
uint32_t boot_0800b7b8(uint32_t v)
{
    __asm volatile ("msr basepri, %0" :: "r" (v) : "memory");
    __asm volatile ("dmb sy" ::: "memory");
    __asm volatile ("isb sy" ::: "memory");
    return 0;
}
