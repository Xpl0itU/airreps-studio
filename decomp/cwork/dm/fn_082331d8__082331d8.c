/*
 * fn_082331d8 — S865 CM4 image, flash 0x082331d8, 14 bytes.
 * Task DM hand candidate from the listing: the [sp] load is the
 * AAPCS fifth argument (a pointer), r3 is the fourth argument.
 * The batch-2 candidate modelled the stack argument as 0.
 *
 * Original disassembly:
 *   ldr r1, [sp]
 *   movs r2, #0
 *   str r2, [r3]
 *   str r2, [r1]
 *   str r2, [r3, #4]
 *   str r2, [r1, #4]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082331d8(uint32_t a0, uint32_t a1, uint32_t a2,
                     uint32_t *a3, uint32_t *stack_arg)
{
    a3[0] = 0;
    stack_arg[0] = 0;
    a3[1] = 0;
    stack_arg[1] = 0;
    return a0;
}
