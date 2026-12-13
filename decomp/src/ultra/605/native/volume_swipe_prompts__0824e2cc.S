/*
 * volume_swipe_prompts__0824e2cc — flash 0x0824E2CC (app+0x872CC)
 * in the S605 CM4 image, 92 bytes of code, no literal pool.
 *
 * Behaviour: volume_swipe_prompts — plays the boundary/normal click
 * prompt for a volume swipe. r0 (kept in r5) is the direction flag:
 * nonzero = up. The handler reads the current level through
 * 0x0820EF7C / 0x0820ED68 (and 0x08226978 on one path), picks a
 * prompt id in r3, then falls into the shared request block, which
 * builds a 16-byte request on the stack ([sp] = prompt id,
 * [sp+4] = 1, rest zero) and calls the prompt request function at
 * 0x08254FD4.
 * Prompt choice in our build: up at max level (0xF) -> 0x34
 * (max), up mid-range -> 0x2E (Slide_Up, the ROFS file our build
 * adds), down -> 0x32, down at min -> 0x33; the min/down branches
 * enter the shared request block at its head. (Stock sent the
 * mid-range up swipe to 0x32 as well and entered the shared block
 * two instructions earlier, via a strd/strh field build — the
 * request bytes on the stack are the same.)
 * docs/ultra-delta-catalogue.md §12.
 * Registers: in: r0 = direction (nonzero = up). Clobbers: r0-r5, lr.
 * Naming: [confidence: evidence] — upstream ULTRA builder records
 * ("605.27 volume click handler at 0x0824E2CC") and the catalogue.
 *
 * NATIVE ULTRA FORM (Task BJ): this is the function as it exists
 * in our own source system, with the ULTRA behaviour written in
 * (the .Lup_test re-route below); the stock form in
 * src/ultra/605/stock/ is the byte-verified base it derives from,
 * and the patch layer in the verification oracle
 * (decomp/tools/oracle_upstream/build_airpods4_605_ultra.py,
 * patch_swipes) is the specification. Byte proof: assembling this
 * file at its flash address reproduces the shipped ULTRA image
 * over the whole span — verified by
 * decomp/tools/verify_ultra_native.py. See decomp/STYLE.md.
 */
    .thumb
    .syntax unified
    .fpu fpv4-sp-d16
    .section .text.volume_swipe_prompts__0824e2cc, "ax", %progbits
    .global volume_swipe_prompts__0824e2cc
    .type volume_swipe_prompts__0824e2cc, %function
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
    bne .Lprompt_up             @ ours: mid-range -> prompt 0x2E
    movs r3, #0x34              @ prompt: maximum
    b .Lrequest_body
.Lprompt_up:
    movs r3, #0x2e              @ prompt: Slide_Up (our ROFS addition)
.Lrequest_body:
    movs r1, #0
    str r3, [sp]
    mov r0, sp
    movs r3, #1
    str r3, [sp, #4]
    str r1, [sp, #8]
    str r1, [sp, #0xc]
    bl vp_request__08254fd4
    add sp, #0x14
    pop {r4, r5, pc}
.Ldown_side:
    cbnz r0, .Lprompt_down
.Lprompt_min:
    movs r3, #0x33              @ prompt: minimum
    b .Lrequest_body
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
    b .Lrequest_body
    .size volume_swipe_prompts__0824e2cc, .-volume_swipe_prompts__0824e2cc
