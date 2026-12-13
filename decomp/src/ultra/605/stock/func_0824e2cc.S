/*
 * func_0824e2cc — flash 0x0824E2CC (app+0x872CC) in the S605 CM4 image,
 * 92 bytes of code, no literal pool.
 *
 * Behaviour: volume_swipe_prompts — plays the boundary/normal click
 * prompt for a volume swipe. r0 (kept in r5) is the direction flag:
 * nonzero = up. The handler reads the current level through
 * 0x0820EF7C / 0x0820ED68 (and 0x08226978 on one path), picks a
 * prompt id in r3, then falls into the shared request block, which
 * builds a 16-byte request on the stack ([sp] = prompt id,
 * [sp+4] = 1 as a 16-bit field, rest zero) and calls the prompt
 * request function at 0x08254FD4.
 * Prompt choice in stock: up at max level (0xF) -> 0x34 (max),
 * up mid-range -> 0x32, down -> 0x32, down at min -> 0x33; there
 * is no distinct up-click — the gap the ULTRA build fills with
 * prompt 0x2E (src/ultra/605/native/).
 * docs/ultra-delta-catalogue.md §12.
 * Registers: in: r0 = direction (nonzero = up). Clobbers: r0-r5, lr.
 * Naming: [confidence: evidence] — upstream ULTRA builder records
 * ("605.27 volume click handler at 0x0824E2CC") and the catalogue.
 *
 * Promotion candidate (Task BJ): verified by the VMA-linked
 * byte-compare in decomp/tools/verify_ultra_native.py.
 * See decomp/STYLE.md.
 */
    .thumb
    .syntax unified
    .fpu fpv4-sp-d16
    .section .text.func_0824e2cc, "ax", %progbits
    .global func_0824e2cc
    .type func_0824e2cc, %function
    .global volume_swipe_prompts__0824e2cc
func_0824e2cc:
volume_swipe_prompts__0824e2cc:
    push {r4, r5, lr}
    sub sp, #0x14
    mov r5, r0                  @ r5 = direction (nonzero = up)
    bl fn_0820ef7c
    cmp r0, #0xf
    bls .Lsecond_query
    movs r1, #1
    movs r0, #0
    bl fn_0820ed68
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
    bl vp_request__08254fd4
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
    bl fn_0820ed68
    uxtb r4, r0
    cbz r5, .Lsecond_down
    bl fn_08226978
    cmp r0, r4
    b .Lup_test
.Lsecond_down:
    cmp r4, #0
    beq .Lprompt_min
.Lprompt_down:
    movs r3, #0x32              @ prompt: down / normal
    b .Lrequest
    .size func_0824e2cc, .-func_0824e2cc
