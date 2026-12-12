/*
 * Assembly reimplementation of the startup scatter-copy helper at
 * flash 0x081CA180 (app+0x180) in the S865 CM4 image.
 * Byte-matching via assembly is the fallback technique for leaf functions
 * whose original code generation (here: ARM Compiler ITTT blocks) GCC
 * does not reproduce from C.
 */
    .thumb
    .syntax unified
    .section .text.scatter_copy, "ax", %progbits
    .global scatter_copy
    .type scatter_copy, %function
scatter_copy:
.Lloop:
    cmp     r2, r3
    ittt    lo
    ldrlo   r0, [r1], #4
    strlo   r0, [r2], #4
    blo     .Lloop
    bx      lr
    .size scatter_copy, .-scatter_copy
