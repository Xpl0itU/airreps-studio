/*
 * func_0824c944 — flash 0x0824C944 in the S705 CM4 image,
 * 92 bytes of code, no literal pool. S705 counterpart of
 * func_0824fe24 (S865); the instruction layout is identical, only
 * the callee addresses differ.
 *
 * Behaviour: volume_swipe_prompts — plays the boundary/normal click
 * prompt for a volume swipe. r0 (kept in r5) is the direction flag:
 * nonzero = up. The handler reads the current level through
 * 0x0820E45C / 0x0820E248 (and 0x08225E4C on one path), picks a
 * prompt id in r3, then falls into the shared request block, which
 * builds a 16-byte request on the stack ([sp] = prompt id,
 * [sp+4] = 1 as a 16-bit field, rest zero) and calls the prompt
 * request function at 0x082535E0.
 * Stock prompt choice: up at max level (0xF) -> 0x34 (max), up or
 * down mid-range -> 0x32, down at min -> 0x33. ULTRA re-routes the
 * non-limit up swipe to the new prompt 0x2E (ROFS Slide_Up) and
 * re-aims the min/down branches at the shared block — see
 * src/ultra/705/native/ and docs/ultra-delta-catalogue.md §3.3.
 * Registers: in: r0 = direction (nonzero = up). Clobbers: r0-r5, lr.
 * Naming: [confidence: evidence] — upstream ULTRA builder records
 * and the catalogue.
 *
 * Promotion candidate (Task R): verified by the VMA-linked
 * byte-compare in decomp/tools/verify_ultra_native.py.
 * See decomp/STYLE.md.
 */
    .thumb
    .syntax unified
    .fpu fpv4-sp-d16
    .section .text.func_0824c944, "ax", %progbits
    .global func_0824c944
    .type func_0824c944, %function
    .global volume_swipe_prompts__0824c944
func_0824c944:
volume_swipe_prompts__0824c944:
    push {r4, r5, lr}
    sub sp, #0x14
    mov r5, r0                  @ r5 = direction (nonzero = up)
    bl fn_0820e45c
    cmp r0, #0xf
    bls .Lsecond_query
    movs r1, #1
    movs r0, #0
    bl fn_0820e248
    uxtb r0, r0
    cbz r5, .Ldown_side
    cmp r0, #0xf
.Lup_test:                      @ re-entry from .Lsecond_query lands on
                                @ the branch itself (flags from cmp r0, r4)
    bne .Lprompt_down           @ stock: mid-range -> prompt 0x32
    movs r3, #0x34              @ prompt: maximum
.Lrequest:
    movs r1, #0
    str r3, [sp]
    mov r0, sp
    movs r3, #1
    strd r1, r1, [sp, #4]
    str r1, [sp, #0xc]
    strh.w r3, [sp, #4]
    bl vp_request__082535e0
    add sp, #0x14
    pop {r4, r5, pc}
.Ldown_side:
    cbnz r0, .Lprompt_down
.Lprompt_min:
    movs r3, #0x33              @ prompt: minimum
    b .Lrequest
.Lsecond_query:
    movs r1, #2
    movs r0, #0
    bl fn_0820e248
    uxtb r4, r0
    cbz r5, .Lsecond_down
    bl fn_08225e4c
    cmp r0, r4
    b .Lup_test
.Lsecond_down:
    cmp r4, #0
    beq .Lprompt_min
.Lprompt_down:
    movs r3, #0x32              @ prompt: down / normal
    b .Lrequest
    .size func_0824c944, .-func_0824c944
