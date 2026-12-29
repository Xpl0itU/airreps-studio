/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * bt_sink_srv_hf_call_state_change — S865 CM4 image, flash 0x082111B0, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082111b0__082111b0.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #0x14]
 *   ldr r1, [pc, #0x14]
 *   movs r2, #0
 *   bl ext_08309260
 *   pop.w {r3, lr}
 *   movs r0, #1
 *   b.w ext_08211158
 *   nop
 *   .word 0x08339484  @ pool +0x18
 *   .word 0x060755c9  @ pool +0x1c
 *   push {r4, r5, r6, r7, lr}
 *   mov r6, r1
 *   sub sp, #0x1c
 *   mov r5, r2
 *   mov r4, r0
 *   cbnz r0, .L8211238_082111b0
 *   ldr r1, [pc, #0x13c]
 *   mov r2, r0
 *   .L82111e0_082111b0:
 *   ldr r0, [pc, #0x13c]
 *   bl ext_08309260
 *   .L82111e6_082111b0:
 *   add sp, #0x1c
 *   pop {r4, r5, r6, r7, pc}
 *   .L82111ea_082111b0:
 *   asr.w r0, r6, r3
 *   lsls r0, r0, #0x1f
 *   bmi .L8211234_082111b0
 *   asr.w r0, r5, r3
 *   tst.w r0, #1
 *   it ne
 *   movne r2, r3
 *   .L82111fe_082111b0:
 *   adds r3, #1
 *   .L8211200_082111b0:
 *   cmp r3, #0xb
 *   bne .L82111ea_082111b0
 *   ldr r3, [pc, #0x11c]
 *   ldr r0, [pc, #0x118]
 *   ldr.w r2, [r3, r2, lsl #2]
 *   ldr.w r3, [r3, r1, lsl #2]
 *   str r2, [sp, #0xc]
 *   mov r7, r4
 *   str r3, [sp, #8]
 *   ldr.w r3, [r7, #4]!
 *   str r3, [sp, #4]
 *   ldr r3, [pc, #0x108]
 *   str r3, [sp]
 *   ldr r1, [pc, #0x108]
 *   movs r3, #1
 *   movw.w r2, #0x327
 *   bl ext_08308db0
 *   cbnz r7, .L8211240_082111b0
 *   ldr r1, [pc, #0x100]
 *   mov r2, r7
 *   b .L82111e0_082111b0
 *   .L8211234_082111b0:
 *   mov r1, r3
 *   b .L82111fe_082111b0
 *   .L8211238_082111b0:
 *   movs r2, #0
 *   mov r1, r2
 *   movs r3, #3
 *   b .L8211200_082111b0
 *   .L8211240_082111b0:
 *   ldr r0, [r4, #4]
 *   bl ext_08288c64
 *   movs r2, #5
 *   movs r1, #0
 *   mov r7, r0
 *   add r0, sp, #0x10
 *   bl ext_0820e48e
 *   mov r0, r5
 *   bl ext_08213398
 *   movs r3, #5
 *   strb.w r0, [sp, #0x11]
 *   ldr.w r0, [r4, #0xa4]
 *   strb.w r3, [sp, #0x10]
 *   bl ext_0820ec9c
 *   cmp r5, #0x10
 *   strb.w r0, [sp, #0x13]
 *   beq .L821129e_082111b0
 *   ldrh r3, [r4, #0x14]
 *   ands.w r2, r3, #0x20
 *   ittee eq
 *   ldrbeq.w r3, [sp, #0x10]
 *   strbeq.w r2, [sp, #0x14]
 *   bicne.w r3, r3, #0x20
 *   strhne r3, [r4, #0x14]
 *   itt eq
 *   orreq.w r3, r3, #8
 *   strbeq.w r3, [sp, #0x10]
 *   ldrh r3, [r4, #0x14]
 *   lsls r2, r3, #0x19
 *   itt mi
 *   bicmi.w r3, r3, #0x40
 *   strhmi r3, [r4, #0x14]
 *   .L821129e_082111b0:
 *   add r1, sp, #0x10
 *   mov r0, r7
 *   bl ext_082134a4
 *   cbz r6, .L82112fe_082111b0
 *   cbnz r5, .L82112b6_082111b0
 *   ldr.w r0, [r4, #0xa4]
 *   mov r2, r5
 *   movs r1, #8
 *   bl ext_0820ed9c
 *   .L82112b6_082111b0:
 *   cmp r6, #0x10
 *   bne .L8211316_082111b0
 *   cmp r5, #0
 *   bne .L82111e6_082111b0
 *   ldrh r3, [r4, #0x14]
 *   lsls r3, r3, #0x1c
 *   bmi .L82112f4_082111b0
 *   add.w r0, r4, #0x1e
 *   bl ext_0820e4b2
 *   cbz r0, .L82112f4_082111b0
 *   movs r0, #0x8c
 *   bl ext_0820e492
 *   ldr r3, [pc, #0x5c]
 *   mov r5, r0
 *   movs r2, #0x8c
 *   add.w r1, r4, #0x16
 *   str r4, [r3]
 *   bl ext_0820e4aa
 *   ldr r0, [pc, #0x50]
 *   movs r2, #0x8c
 *   mov r1, r5
 *   bl ext_082522c0
 *   mov r0, r5
 *   bl ext_0820e486
 *   .L82112f4_082111b0:
 *   ldrh r3, [r4, #0x14]
 *   bic.w r3, r3, #8
 *   strh r3, [r4, #0x14]
 *   b .L82111e6_082111b0
 *   .L82112fe_082111b0:
 *   cmp r5, #0
 *   beq .L82112f4_082111b0
 *   ldr.w r0, [r4, #0xa4]
 *   mov r2, r6
 *   movs r1, #7
 *   bl ext_0820ed9c
 *   bl ext_0821a174
 *   strh.w r0, [r4, #0xaa]
 *   .L8211316_082111b0:
 *   cmp r5, #0
 *   beq .L82112f4_082111b0
 *   b .L82111e6_082111b0
 *   .word 0x06075605  @ pool +0x16c
 *   .word 0x08339484  @ pool +0x170
 *   .word 0x08310d5c  @ pool +0x174
 *   .word 0x08310998  @ pool +0x178
 *   .word 0x08310d0c  @ pool +0x17c
 *   .word 0x06075640  @ pool +0x180
 *   .word 0x14233010  @ pool +0x184
 *   .word 0xf8122002  @ pool +0x188
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e486(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e48e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e492(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ec9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ed9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08211158(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08213398(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082134a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821a174(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082522c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288c64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308db0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t bt_sink_srv_hf_call_state_change(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;

    /* push {r3, lr} */
    r0 = 0x08339484u; /* ldr r0, [pc, #0x14] — literal pool value */
    r1 = 0x060755c9u; /* ldr r1, [pc, #0x14] — literal pool value */
    r2 = 0;
    (void)ext_08309260(r0, r1, r2, a3);
    /* pop.w {r3, lr} */
    return ext_08211158(1, a1, a2, a3);
}
