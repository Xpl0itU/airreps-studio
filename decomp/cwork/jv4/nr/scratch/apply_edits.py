#!/usr/bin/env python3
"""Apply the JV4 NR .S edits to the label-form section texts.
Every replacement is exact-match asserted. Writes fixed_<sym>.s
(full standalone files incl. HDR) and builds them."""
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
import sect


def rep(text, old, new, count=1):
    assert text.count(old) == count, (old[:60], text.count(old))
    return text.replace(old, new)


# ---------------- refresh 0x081fa540 ----------------
t = (sect.SCR / "label_app_fn_081fa540.s").read_text()
body = t[len(sect.HDR):]

# 1. drop the [sp,#4] stack-slot store (slot never read by the unit;
#    producer ldrb stays, r3 overwritten two insns later)
body = rep(body, "    str r3, [sp, #4]\n", "")
# 2. epilogue: return value via the r0 slot + single full pop
body = rep(body,
           "    bl ext_082832ec\n"
           "    mov r0, r4\n"
           "    add sp, #0xc\n"
           "    pop {r4, r5, pc}\n",
           "    bl ext_082832ec\n"
           "    str r4, [sp]\n"
           "    pop {r0, r1, r2, r4, r5, pc}\n")
# 3. mov+cmp -> movs (flags from the move)
body = rep(body,
           "    bl ext_08295e70\n"
           "    mov r1, r0\n"
           "    cmp r0, #0\n"
           "    beq .L81fa56a_081fa540\n",
           "    bl ext_08295e70\n"
           "    movs r1, r0\n"
           "    beq .L81fa56a_081fa540\n")
# 4. the fix at the [ctx+6]==0x40 compare point
body = rep(body,
           "    bne .L81fa5aa_081fa540\n"
           "    movs r3, #1\n",
           "    bne .L81fa5aa_081fa540\n"
           "    ldr r3, .Lpool_link_1fa540\n"
           "    ldrb r3, [r3]\n"
           "    cmp r3, #0x40\n"
           "    bne .L81fa56a_081fa540\n"
           "    movs r3, #1\n")
# 5. stubs derive from the kept 0xf8300002 word
body = rep(body,
           ".L81fa5a6_081fa540:\n"
           "    ldr r4, .Lpool_080_1fa540\n"
           "    b .L81fa56c_081fa540\n",
           ".L81fa5a6_081fa540:\n"
           "    ldr r4, .Lpool_07c_1fa540\n"
           "    subs r4, #1\n"
           "    b .L81fa56c_081fa540\n")
body = rep(body,
           ".L81fa5aa_081fa540:\n"
           "    ldr r4, .Lpool_084_1fa540\n"
           "    b .L81fa56c_081fa540\n",
           ".L81fa5aa_081fa540:\n"
           "    ldr r4, .Lpool_07c_1fa540\n"
           "    subs r4, #2\n"
           "    b .L81fa56c_081fa540\n")
# 6. pool: drop the two derived words, drop the nop, add link word
body = rep(body,
           "    b .L81fa56c_081fa540\n"
           "    nop\n",
           "    b .L81fa56c_081fa540\n")
body = rep(body,
           ".Lpool_080_1fa540:\n"
           "    .word 0xf8300001  @ pool +0x80\n"
           ".Lpool_084_1fa540:\n"
           "    .word 0xf8300000  @ pool +0x84\n",
           ".Lpool_link_1fa540:\n"
           "    .word 0x14241944  @ Task NR: AWS link byte\n")
(sect.SCR / "fixed_app_fn_081fa540.s").write_text(sect.HDR + body)
b = sect.build("app_fn_081fa540", 0x081FA540, body,
               "fixed_app_fn_081fa540")
ref = sect.seg_slice(0x081FA540, 136)
print("refresh built", len(b))
diff = [i for i in range(136) if b[i] != ref[i]]
print("refresh diff bytes vs stock:", len(diff),
      "ranges:", diff[:4], "...", diff[-4:] if diff else "")

# ---------------- handler 0x081fab14 ----------------
t = (sect.SCR / "label_rhos_event_handler__081fab14.s").read_text()
body = t[len(sect.HDR):]

# H1. entry: r4 := r2 (base-1) instead of recomputing base;
#     downstream imm adjusts 6->5 and the later subs r4,#1 drops.
#     mov does not touch flags (bls still sees cmp r2,#1).
body = rep(body, "    add.w r4, r0, #-0x50000000\n",
           "    mov r4, r2\n")
body = rep(body, "    subs r2, r4, #6\n", "    subs r2, r4, #5\n")
body = rep(body, ".L81fab64_081fab14:\n    subs r4, #1\n",
           ".L81fab64_081fab14:\n")
# H2. 0x142318e6-0x36 == ctx == r5
body = rep(body, "    sub.w r0, r1, #0x36\n", "    mov r0, r5\n")
body = rep(body, "    sub.w r0, r2, #0x36\n", "    mov r0, r5\n")
# H3. constant folds (site +2, pool word -4 each)
body = rep(body,
           "    ldr r1, .Lpool_2ac_1fab14\n    movs r2, #1\n",
           "    ldr r1, .Lpool_2a4_1fab14\n    adds r1, #0x4f\n"
           "    movs r2, #1\n")
body = rep(body,
           "    ldr r1, .Lpool_2b0_1fab14\n"
           "    ldr r0, .Lpool_2a8_1fab14\n    movs r2, #0\n",
           "    ldr r1, .Lpool_2a4_1fab14\n    adds r1, #0x9e\n"
           "    ldr r0, .Lpool_2a8_1fab14\n    movs r2, #0\n")
body = rep(body,
           "    ldr r1, .Lpool_2b4_1fab14\n    str r2, [sp]\n",
           "    ldr r1, .Lpool_2a4_1fab14\n    adds r1, #0xe0\n"
           "    str r2, [sp]\n")
body = rep(body,
           "    ldr r0, .Lpool_2d0_1fab14\n.L81facc6_081fab14:\n",
           "    ldr r0, .Lpool_2d4_1fab14\n    subs r0, #5\n"
           ".L81facc6_081fab14:\n")
body = rep(body,
           ".L81fadb0_081fab14:\n    ldr r4, .Lpool_2f0_1fab14\n",
           ".L81fadb0_081fab14:\n    ldr r4, .Lpool_2d4_1fab14\n"
           "    subs r4, #9\n")
body = rep(body,
           "    ldr r0, .Lpool_2dc_1fab14\n    movs r2, #0x64\n",
           "    ldr r0, .Lpool_2e8_1fab14\n    adds r0, #0x18\n"
           "    movs r2, #0x64\n")
# H4. the fix, id-9 case, between payload check and [ctx+7] store
body = rep(body,
           "    mov r1, r0\n    cmp r0, #0\n"
           "    beq.w .L81fab86_081fab14\n    movs r2, #6\n"
           "    ldr r0, .Lpool_2a0_1fab14\n",
           "    mov r1, r0\n    cmp r0, #0\n"
           "    beq.w .L81fab86_081fab14\n"
           "    ldrb r3, [r5, #6]\n    cmp r3, #0x40\n"
           "    bne .Lnr_id9_1fab14\n"
           "    ldr r3, .Lpool_link_1fab14\n    ldrb r3, [r3]\n"
           "    cmp r3, #0x40\n    bne.w .L81fab86_081fab14\n"
           ".Lnr_id9_1fab14:\n"
           "    movs r2, #6\n"
           "    ldr r0, .Lpool_2a0_1fab14\n")
# H5. pool: drop folded words, add link word
for off, val in [("2ac", "0x060276e6"), ("2b0", "0x06027735"),
                 ("2b4", "0x06027777"), ("2d0", "0x03fffff5"),
                 ("2dc", "0x0830f632"), ("2f0", "0x03fffff1")]:
    body = rep(body,
               f".Lpool_{off}_1fab14:\n"
               f"    .word {val}  @ pool +0x{off}\n", "")
body = rep(body,
           "    .size rhos_event_handler__081fab14, "
           ".-rhos_event_handler__081fab14\n",
           ".Lpool_link_1fab14:\n"
           "    .word 0x14241944  @ Task NR: AWS link byte\n"
           "    .size rhos_event_handler__081fab14, "
           ".-rhos_event_handler__081fab14\n")
(sect.SCR / "fixed_rhos_event_handler__081fab14.s").write_text(
    sect.HDR + body)
b = sect.build("rhos_event_handler__081fab14", 0x081FAB14, body,
               "fixed_rhos_event_handler__081fab14")
print("handler built", len(b))
