/*
 * volume_swipe_prompts__0824c944 — flash 0x0824C944 in the S705 CM4 image,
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
 * Prompt choice in our build: up at max level (0xF) -> 0x34
 * (max), up mid-range -> 0x2E (Slide_Up, the ROFS file our build
 * adds), down -> 0x32, down at min -> 0x33; the min/down branches
 * enter the shared request block at its head. (Stock sent the
 * mid-range up swipe to 0x32 as well and entered the shared block
 * two instructions earlier, via a strd/strh field build — the
 * request bytes on the stack are the same.)
 * docs/ultra-delta-catalogue.md §3.3.
 * Registers: in: r0 = direction (nonzero = up). Clobbers: r0-r5, lr.
 * Naming: [confidence: evidence] — upstream ULTRA builder records
 * and the catalogue.
 *
 * NATIVE ULTRA FORM (Task R): this is the function as it exists
 * in our own source system, with the ULTRA behaviour written in
 * (the .Lkey_absent / re-route blocks below); the stock form in
 * src/ is the byte-verified base it derives from, and the patch
 * layer in the verification oracle (decomp/tools/
 * verify_ultra_oracle.py) is the specification. Byte proof:
 * assembling this file at its flash address reproduces the shipped
 * ULTRA image over the whole span — verified by
 * decomp/tools/verify_ultra_native.py. See decomp/STYLE.md.
 */
    .thumb
    .syntax unified
    .fpu fpv4-sp-d16
    .section .text.volume_swipe_prompts__0824c944, "ax", %progbits
    .global volume_swipe_prompts__0824c944
    .type volume_swipe_prompts__0824c944, %function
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
    bne .Lrequest_up            @ up, below max -> Slide_Up prompt
    movs r3, #0x34              @ prompt: maximum
    b .Lrequest
.Lrequest_up:
    movs r3, #0x2e              @ prompt: Slide_Up (ROFS rid 0x010E)
.Lrequest:                      @ shared request block: build the 16-byte
                                @ request ([sp] = prompt id, byte 4 = 1)
    movs r1, #0
    str r3, [sp]
    mov r0, sp
    movs r3, #1
    str r3, [sp, #4]
    str r1, [sp, #8]
    str r1, [sp, #0xc]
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
    .size volume_swipe_prompts__0824c944, .-volume_swipe_prompts__0824c944
