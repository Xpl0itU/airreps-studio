/* hal_audio_device_set_anc_w2 — DSP0 image file offset 0x2B0FC (Ghidra readable-C tier, Xtensa HiFi DSP0; no byte-compare exists for this image (see decomp/TOOLCHAIN.md)).
 *
 * Wrapper 2 of the hal_audio_device_set_anc family: same 0x4C-stride descriptor shape as w1, different callee.
 * Naming: [confidence: evidence] — see decomp/STYLE.md. Locals use
 * the STYLE.md scheme (argN = argument N (register order); u32_N/i32_N/...
 * typed locals; stack_<t>_<off> keeps its stack offset;
 * g_<t>_<addr> keeps its global's address). Address-bearing
 * identifiers (DAT_/LAB_/func_0x callees) are annotations and
 * are never renamed. Cleanup is rename/comment-only, proven by
 * tools/rename_only_check.py; the Ghidra original header and
 * warnings follow below.
 */

undefined4 hal_audio_device_set_anc_w2(short dev_idx,undefined4 value)

{
  undefined4 u32_1;
  
  u32_1 = (*DAT_0002b0f8)(dev_idx * 0x4c + DAT_0002b0f4,value);
  return u32_1;
}


