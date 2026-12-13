/* anc_init — DSP0 image file offset 0x51130 (Ghidra readable-C tier, Xtensa HiFi DSP0; no byte-compare exists for this image (see decomp/TOOLCHAIN.md)).
 *
 * ANC initialisation: creates the ANC_timer and ANC_mic_switch_timer and zeroes the 796-byte ANC state struct at 0x04561E7C. Doc: anc-control-path.md section 1.
 * Naming: [confidence: evidence] — see decomp/STYLE.md. Locals use
 * the STYLE.md scheme (argN = argument N (register order); u32_N/i32_N/...
 * typed locals; stack_<t>_<off> keeps its stack offset;
 * g_<t>_<addr> keeps its global's address). Address-bearing
 * identifiers (DAT_/LAB_/func_0x callees) are annotations and
 * are never renamed. Cleanup is rename/comment-only, proven by
 * tools/rename_only_check.py; the Ghidra original header and
 * warnings follow below.
 * Structure note (Task Q): the body keeps its Ghidra-export shape
 * on purpose. No execution route exists for this image (Unicorn has
 * no Xtensa arch, capstone 5.0.7 has no Xtensa backend — see
 * decomp/COVERAGE.md), so no semantic-equivalence proof for a
 * restructured body is possible; per the gate rule, cleanup here is
 * rename/comment-only.
 */

void anc_init(void)

{
  undefined4 u32_1;
  undefined4 u32_2;
  uint u32_3;
  undefined1 *uptr_4;
  int i32_5;
  undefined4 *uptr_6;
  undefined4 *uptr_7;
  uint u32_8;
  undefined4 u32_9;
  undefined4 stack_u32_2c;
  undefined4 stack_u32_28;
  undefined4 stack_u32_24;
  
  uptr_6 = DAT_000510d4;
  (*DAT_00051100)(DAT_000510d4,0,0x31c);
  i32_5 = DAT_000510d8;
  (*DAT_00051104)(DAT_000510d8 + 0x1d0,0,0x24);
  (*DAT_00051108)(DAT_000510dc,0,0x178);
  u32_2 = (*DAT_0005110c)(DAT_000510e0,4,1,0,DAT_000510e4);
  *uptr_6 = u32_2;
  (*DAT_00051110)(DAT_000510e8);
  u32_1 = DAT_000510f4;
  u32_2 = DAT_000510f0;
  uptr_7 = (undefined4 *)(i32_5 + 0x1ac);
  uptr_4 = (undefined1 *)(i32_5 + 0x1c4);
  i32_5 = 6;
  uptr_6 = DAT_000510ec;
  do {
    u32_9 = *uptr_6;
    *uptr_4 = 6;
    u32_9 = (*DAT_00051114)(u32_2,0x82,0,u32_9,u32_1);
    i32_5 = i32_5 + -1;
    *uptr_7 = u32_9;
    u32_9 = DAT_000510f8;
    uptr_6 = uptr_6 + 1;
    uptr_4 = uptr_4 + 1;
    uptr_7 = uptr_7 + 1;
  } while (i32_5 != 0);
  stack_u32_28 = 0x10000;
  stack_u32_2c = 1;
  stack_u32_24 = DAT_000510f8;
  (*DAT_00051118)(&stack_u32_2c);
  stack_u32_2c = 1;
  stack_u32_24 = u32_9;
  stack_u32_28 = 0x20000;
  (*DAT_0005111c)(&stack_u32_2c);
  (*DAT_00051120)(8);
  (*DAT_00051124)(8,DAT_000510fc);
  (*DAT_00051128)(8);
  u32_3 = 0;
  do {
    u32_8 = u32_3 + 2;
    if (u32_3 >> 2 == 0) {
      u32_8 = u32_3;
    }
    (*DAT_0005112c)(u32_8,u32_8);
    u32_3 = u32_3 + 1;
  } while (u32_3 != 6);
  return;
}


