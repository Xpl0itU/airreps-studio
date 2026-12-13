/* hal_audio_device_set_anc_w4 — DSP0 image file offset 0x2B148 (Ghidra readable-C tier, Xtensa HiFi DSP0; no byte-compare exists for this image (see decomp/TOOLCHAIN.md)).
 *
 * Wrapper 4 of the hal_audio_device_set_anc family: calls the setter, issues a memw() barrier, and calls a second setter only while the guard global is zero.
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

void hal_audio_device_set_anc_w4(short dev_idx,undefined4 value)

{
  int i32_1;
  
  i32_1 = dev_idx * 0x4c + DAT_0002b138;
  (*DAT_0002b140)(i32_1,value);
  memw();
  if (*DAT_0002b13c != 0) {
    return;
  }
  (*DAT_0002b144)(i32_1,value);
  return;
}


