/* anc_ramp_timer_mutex_give — DSP0 image file offset 0x0AAB8 (Ghidra readable-C tier, Xtensa HiFi DSP0; no byte-compare exists for this image (see decomp/TOOLCHAIN.md)).
 *
 * Ramp-timer mutex/semaphore give helper: reads a counter from the ANC state struct (+0x78); negative -> semaphore-style give with 4 args, otherwise mutex-style give with a timeout out-parameter. Logs 'anc_ramp_timer_mutex_give error' (string at file 0x9EF40). Doc: anc-control-path.md.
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

void anc_ramp_timer_mutex_give(void)

{
  int i32_1;
  int aiStack_24 [9];
  
  i32_1 = *(int *)(DAT_0000aaa8 + 0x78);
  if (i32_1 != 0) {
    if (*DAT_0000aaac < 0) {
      i32_1 = (*DAT_0000aae8)(i32_1,0,0,0);
      if (i32_1 == 0) {
        (*DAT_0000aafc)(DAT_0000aaf8);
        return;
      }
    }
    else {
      aiStack_24[0] = 0;
      (*DAT_0000aab0)(i32_1,aiStack_24);
      if (aiStack_24[0] != 0) {
        (*DAT_0000aab4)();
        return;
      }
    }
  }
  return;
}


