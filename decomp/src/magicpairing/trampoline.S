/* Thumb-2 Assembly Trampolines for AACP Unknown-Opcode, Unknown-Control-ID, & Partner AWS RX Hooks
 * Compiled with -DTARGET_865, -DTARGET_705, or -DTARGET_605 via preprocessor (.S). */
.syntax unified
.thumb
.text

#if defined(TARGET_705)
  #define AACP_FREE_EXIT       0x082573CD
  #define AACP_UNK_RESUME      0x0825752B
  #define AACP_UNK_FMT         0x060B6DCA
  #define AACP_UNK_CTRL_RESUME 0x082575B7
  #define AACP_UNK_CTRL_FMT    0x060B6D75
  #define AWS_RX_RESUME        0x08258521
#elif defined(TARGET_605) || defined(TARGET_S605)
  #define AACP_FREE_EXIT       0x08259435
  #define AACP_UNK_RESUME      0x08259595
  #define AACP_UNK_FMT         0x060B8E18
  #define AACP_UNK_CTRL_RESUME 0x0825961F
  #define AACP_UNK_CTRL_FMT    0x060B8DC3
  #define AWS_RX_RESUME        0x0825A565
#else
  #define AACP_FREE_EXIT       0x0825A90D
  #define AACP_UNK_RESUME      0x0825AA77
  #define AACP_UNK_FMT         0x060B72E4
  #define AACP_UNK_CTRL_RESUME 0x0825AB0B
  #define AACP_UNK_CTRL_FMT    0x060B71ED
  #define AWS_RX_RESUME        0x0825BAE5
#endif

.thumb_func
.global mp_aacp_hook_trampoline
mp_aacp_hook_trampoline:
    push    {r3, lr}
    mov     r0, r4
    mov     r1, r5
    adds    r2, r6, #7
    uxth    r2, r2
    bl      mp_aacp_handle_ext
    pop     {r3, lr}
    cbz     r0, .Laacp_fallback
    ldr     r0, .Lfree_exit
    bx      r0
.Laacp_fallback:
    str     r3, [sp]
    ldr     r1, .Lfmt_unk_op
    ldr     r0, .Lunk_resume
    bx      r0

/* Entry from AACP 0x0009 unknown control-ID path (0x0825AB06 on 865 / 0x082575B2 on 705 / 0x0825961A on 605):
 * Displaced 4 bytes: `ldr r1, [pc, #196]; str r7, [sp, #0]`
 * r4 = slot, r5 = pkt, r6 = pkt_len - 7, r7 = pkt[6] (control ID) */
.thumb_func
.global mp_aacp_ctrl_trampoline
mp_aacp_ctrl_trampoline:
    push    {r3, lr}
    mov     r0, r4
    mov     r1, r5
    adds    r2, r6, #7
    uxth    r2, r2
    bl      mp_aacp_handle_ctrl
    pop     {r3, lr}
    cbz     r0, .Lctrl_fallback
    ldr     r0, .Lfree_exit
    bx      r0
.Lctrl_fallback:
    ldr     r1, .Lfmt_unk_ctrl
    str     r7, [sp]
    ldr     r0, .Lctrl_resume
    bx      r0

/* Entry from Partner AWS RX prologue (0x0825BAE0 on 865 / 0x0825851C on 705 / 0x0825A560 on 605):
 * Displaced 4 bytes: `push {r4, r5, r6, lr}; mov r5, r1`
 * r0 = data, r1 = len */
.thumb_func
.global mp_aws_rx_trampoline
mp_aws_rx_trampoline:
    push    {r0, r1, r2, lr}        @ save r0, r1 + 8B alignment
    bl      mp_aws_rx_handle
    cbz     r0, .Laws_fallback
    pop     {r0, r1, r2, pc}        @ handled 0x5A -> return cleanly
.Laws_fallback:
    pop     {r0, r1, r2, lr}
    push    {r4, r5, r6, lr}        @ execute displaced instruction 1
    mov     r5, r1                  @ execute displaced instruction 2
    ldr     r3, .Laws_resume
    bx      r3

.align 2
.Lfree_exit:    .word AACP_FREE_EXIT
.Lunk_resume:   .word AACP_UNK_RESUME
.Lfmt_unk_op:   .word AACP_UNK_FMT
.Lctrl_resume:  .word AACP_UNK_CTRL_RESUME
.Lfmt_unk_ctrl: .word AACP_UNK_CTRL_FMT
.Laws_resume:   .word AWS_RX_RESUME
