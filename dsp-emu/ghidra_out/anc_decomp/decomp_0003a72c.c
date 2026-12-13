/* buffer_pool_allocator — DSP0 image file offset 0x3A72C (Ghidra readable-C tier, Xtensa HiFi DSP0; no byte-compare exists for this image (see decomp/TOOLCHAIN.md)).
 *
 * Buffer-pool allocator (per anc-audio-interface.md): scans a table for the 0x20 marker to size a block, allocates, stores the handle at struct +0xA8 (uptr_1[0x2A]) and zeroes the block. Not the stream task loop.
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

void buffer_pool_allocator(void)

{
  undefined4 *uptr_1;
  int i32_2;
  int i32_3;
  int *iptr_4;
  
  uptr_1 = DAT_0003a714;
  if (*DAT_0003a710 == 0x20) {
    i32_2 = 0x1010;
  }
  else {
    i32_2 = 0x1010;
    iptr_4 = DAT_0003a710;
    do {
      iptr_4 = iptr_4 + 1;
      i32_2 = i32_2 + 0x10;
    } while (*iptr_4 != 0x20);
  }
  i32_3 = (*DAT_0003a720)(*DAT_0003a714,i32_2,0);
  uptr_1[0x2a] = i32_3;
  if (i32_3 == 0) {
    (*DAT_0003a724)(DAT_0003a718,DAT_0003a71c,0xb8);
    i32_3 = uptr_1[0x2a];
  }
  (*DAT_0003a728)(i32_3,0,i32_2);
  return;
}


