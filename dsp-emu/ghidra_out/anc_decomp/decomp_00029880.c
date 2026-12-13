/* adap_pt_omix_switch — DSP0 image file offset 0x29880 (Ghidra readable-C tier, Xtensa HiFi DSP0; no byte-compare exists for this image (see decomp/TOOLCHAIN.md)).
 *
 * ADAP_PT (adaptive passthrough) OMIX switch in the hw_vivid_passthru module: selects 1 of 11 config tables plus a config code and calls the coefficient setter at runtime; changes are timer-driven and ramped under a mutex. Doc: anc-control-path.md section 3.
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

undefined4 adap_pt_omix_switch(int arg1,int arg2,int arg3)

{
  int i32_1;
  undefined4 u32_2;
  undefined4 u32_3;
  
  (*DAT_00029868)(DAT_00029858,DAT_0002985c,7,arg2,*(undefined4 *)(arg1 + 0x14),
                  *(undefined4 *)(arg1 + 0x20),*(undefined4 *)(arg1 + 8),
                  *(undefined4 *)(arg1 + 0x18),1,arg3);
  if (arg3 == 0) {
    if (arg2 == 5) {
      i32_1 = *(int *)(arg1 + 0x20);
      if (i32_1 != 2) {
        if (i32_1 == 1) {
          (*DAT_00029a5c)(DAT_00029964,DAT_00029968,0);
          goto LAB_00029a7c;
        }
        if (i32_1 != 0) goto LAB_00029a8d;
      }
      (*DAT_0002996c)(DAT_0002995c,DAT_00029960,0);
LAB_00029992:
      u32_3 = 0x2b;
      u32_2 = DAT_00029958;
LAB_00029a81:
      (*DAT_00029a60)(u32_2,u32_3,1,1,arg1);
    }
    else if (arg2 == 7) {
      if (*(int *)(arg1 + 0x20) == 1) {
        (*DAT_000299a4)(DAT_0002999c,DAT_000299a0,0);
LAB_00029a7c:
        u32_3 = 0x21;
        u32_2 = DAT_00029a50;
        goto LAB_00029a81;
      }
      if (*(int *)(arg1 + 0x20) == 0) {
        (*DAT_000298f4)(DAT_000298ec,DAT_000298f0,0);
        goto LAB_00029992;
      }
    }
LAB_00029a8d:
    (*DAT_00029a64)(0,0);
    (*DAT_00029a68)();
    (*DAT_00029a6c)(0);
    u32_2 = DAT_00029a54;
    goto LAB_00029aa8;
  }
  (*DAT_0002986c)(0,*(undefined1 *)(arg1 + 0x20));
  (*DAT_00029870)(0,*(undefined4 *)(arg1 + 0x14));
  (*DAT_00029874)(1);
  (*DAT_00029878)(0,1);
  if (arg2 == 5) {
    i32_1 = *(int *)(arg1 + 0x20);
    if (i32_1 == 2) {
      (*DAT_000299c8)(DAT_000299bc,DAT_000299c0,0);
      u32_3 = 0x98;
      u32_2 = DAT_000299c4;
    }
    else {
      if (i32_1 == 1) {
        (*DAT_000299f8)(DAT_000299e8,DAT_000299ec,0);
        goto LAB_00029a16;
      }
      if (i32_1 != 0) goto LAB_00029a28;
      (*DAT_0002992c)(DAT_00029920,DAT_00029924,0);
      u32_3 = 0x97;
      u32_2 = DAT_00029928;
    }
LAB_00029a1c:
    (*DAT_000299fc)(u32_2,u32_3,1,1,arg1);
  }
  else if (arg2 == 7) {
    (*DAT_0002987c)(DAT_00029860,DAT_00029864,0);
LAB_00029a16:
    u32_3 = 0x9a;
    u32_2 = DAT_000299e4;
    goto LAB_00029a1c;
  }
LAB_00029a28:
  (*DAT_00029a00)(0xc0000000,0x10000000,0x10000000);
  (*DAT_00029a04)(DAT_000299f0,0x100,0x100);
  u32_2 = DAT_000299f4;
LAB_00029aa8:
  (*DAT_00029a70)(DAT_00029a58,u32_2,0);
  return 0;
}


