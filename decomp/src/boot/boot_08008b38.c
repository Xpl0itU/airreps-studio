/*
 * boot_08008b38 — boot-region function at 0x08008b38, promoted to C
 * (Task BY, 2026-12-14). Tier C-byte: compiled with gcc13 -Os
 * (see cbuild.json) the object is byte-identical to the
 * original extent; the build links this file's section in
 * place of the former .byte body. Byte-pass set: gcc13@-Os, gcc15@-Os.
 * Proof record: decomp/cwork/results-bootregion-by.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
__attribute__((section(".text.func_08008b38"), used))
void boot_08008b38(void)
{
    register uint8_t *dst __asm__ ("r0");
    register uint32_t val __asm__ ("r1");
    register uintptr_t e __asm__ ("r2");
    register uint8_t *p __asm__ ("r3");
    __asm__ ("mov %0, %1" : "=r" (p) : "r" (dst));
    e = (uintptr_t)dst + e;
    while (p != (uint8_t *)e)
        *p++ = (uint8_t)val;
}
