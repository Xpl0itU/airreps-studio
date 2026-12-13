/* audio_ccni_msg_cb_pool_init — DSP0 image file offset 0x322F4 (Ghidra readable-C tier, Xtensa HiFi DSP0; no byte-compare exists for this image (see decomp/TOOLCHAIN.md)).
 *
 * Initialises the AUDIO CCNI message-callback memory pool: allocates 0x600 bytes, zeroes it, stores it at ctx+0x24 with a list head at ctx+0x28; logs 'AUDIO CCNI MSG CB malloc mem poll failed !!' on failure. This is the CM4->DSP command path ANC commands travel on.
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

/* WARNING: Control flow encountered bad instruction data */

undefined4 audio_ccni_msg_cb_pool_init(void)

{
  int i32_1;
  int i32_2;
  
  i32_2 = DAT_000322c0;
  if (*(short *)(DAT_000322c0 + 4) == 0) {
    i32_1 = (*DAT_000322dc)(0x600);
    *(int *)(i32_2 + 0x24) = i32_1;
    if (i32_1 == 0) {
      (*DAT_000322ec)(DAT_000322c4,DAT_000322c8,0x45a);
      return 0;
    }
    (*DAT_000322e0)(i32_1,0,0x600);
  }
  i32_2 = *(int *)(i32_2 + 0x28);
  if (i32_2 != 0) {
    if (*(int *)(i32_2 + 8) != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  i32_2 = (*DAT_000322e4)();
  if (i32_2 != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  (*DAT_000322f0)(DAT_000322cc,DAT_000322d0,0);
  return 0;
}


