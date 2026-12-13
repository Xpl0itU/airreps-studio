/* stream_function_hw_vivid_passthru_initialize — DSP0 image file offset 0x53368 (Ghidra readable-C tier, Xtensa HiFi DSP0; no byte-compare exists for this image (see decomp/TOOLCHAIN.md)).
 *
 * Full Adapt ANC stream initialiser for hw_vivid_passthru; names itself via the string at file 0x9F7B4 and emits '[Full Adapt ANC]Wrong buffer size'. Doc: anc-control-path.md section 6.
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

undefined4 stream_function_hw_vivid_passthru_initialize(void)

{
  undefined4 *uptr_1;
  int i32_2;
  undefined *uptr_3;
  undefined *uptr_4;
  undefined4 u32_5;
  undefined4 extraout_a3;
  undefined4 u32_6;
  
  uptr_1 = DAT_00053328;
  uptr_4 = (undefined *)(*(code *)*DAT_00053328)();
  u32_5 = (*(code *)uptr_1[4])();
  (*DAT_00053350)(1,DAT_0005332c,2,u32_5,uptr_4);
  u32_5 = DAT_00053334;
  i32_2 = DAT_00053330;
  if (*(int *)(DAT_00053330 + 0x31c) == 0) {
    (*DAT_00053358)(DAT_00053334,0,PTR_DAT_00053338);
    uptr_3 = PTR_DAT_0005333c;
    *(undefined4 *)(i32_2 + 0x31c) = u32_5;
    u32_5 = DAT_00053340;
    u32_6 = extraout_a3;
    if (uptr_3 <= uptr_4) {
      (*DAT_0005335c)(DAT_00053340,DAT_00053344,0x196);
      return 0;
    }
  }
  else {
    u32_5 = 1;
    u32_6 = DAT_00053348;
    if (*(char *)(*(int *)(DAT_00053330 + 0x31c) + 5) != '\0') {
      (*DAT_00053354)(1,DAT_00053348,0);
      goto LAB_000533da;
    }
  }
  (*DAT_00053360)(u32_5,u32_6);
LAB_000533da:
  (*DAT_00053364)(1,DAT_0005334c,0);
  return 1;
}


