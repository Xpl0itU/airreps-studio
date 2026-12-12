/* fn_083138f8 — flash 0x083138F8, S865 CM4 app segment (Ghidra readable-C tier, NOT byte-verified).
 *
 * Four-argument void routine; identity not yet established.
 * Naming: [confidence: unresolved] — see decomp/STYLE.md. Locals use
 * the STYLE.md scheme (argN = AAPCS argument N; u32_N/i32_N/...
 * typed locals; stack_<t>_<off> keeps its stack offset;
 * g_<t>_<addr> keeps its global's address). Address-bearing
 * identifiers (DAT_/LAB_/func_0x callees) are annotations and
 * are never renamed. Cleanup is rename/comment-only, proven by
 * tools/rename_only_check.py; the Ghidra original header and
 * warnings follow below.
 * Structure note (Task Q): the body below keeps its Ghidra-export
 * shape on purpose. The body reads many absolute globals (a large state block), so the semantic harness faults on the original itself and no equivalence proof route exists for a restructured body.
 * Per the gate rule (STYLE.md), a restructured body is adopted only
 * with a passed equivalence proof; until one exists, rename/comment
 * cleanup is as far as this file goes.
 */
/* Ghidra decompilation of flash 0x083138F8 (fn_083138f8) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

void fn_083138f8(uint arg1,int arg2,int arg3,uint arg4)

{
  char chr_1;
  byte u8_2;
  undefined2 u32_3;
  undefined1 u32_4;
  uint u32_5;
  int i32_6;
  int i32_7;
  uint u32_8;
  int unaff_r4;
  int unaff_r5;
  int i32_9;
  int i32_10;
  int i32_11;
  int unaff_r10;
  code *UNRECOVERED_JUMPTABLE;
  
  arg1 = (int)arg1 >> (arg1 & 0xff);
  i32_9 = unaff_r5 + arg1 + (uint)(0x53 < arg4) + unaff_r10;
  *(int *)(g_i32_08313a28 + unaff_r4) = i32_9;
  i32_10 = g_i32_08313a88;
  i32_7 = *(int *)(arg3 + i32_9);
  *(char *)(arg1 + arg2) = (char)arg2;
  *(char *)(arg1 + i32_10) = (char)arg2;
  u32_4 = (undefined1)g_i32_08313a28;
  *(undefined1 *)(arg1 + g_i32_08313a28) = u32_4;
  *(undefined1 *)(arg1 + i32_10 + -0x4f) = u32_4;
  u32_4 = (undefined1)g_i32_08313a3c;
  *(undefined1 *)(arg1 + g_i32_08313a3c) = u32_4;
  *(undefined1 *)(arg1 + i32_10 + -0x9e) = u32_4;
  i32_11 = g_i32_08313a84;
  i32_6 = g_i32_08313a50;
  i32_9 = g_i32_08313a48;
  u32_5 = (int)arg1 >> (arg1 & 0xff);
  i32_10 = i32_10 + -0xed + u32_5 + (uint)(0x53 < *(ushort *)(arg1 + i32_10 + -0xed)) + unaff_r10
  ;
  *(short *)(g_i32_08313a74 + g_i32_08313a48) = (short)i32_10;
  u32_3 = *(undefined2 *)(i32_7 + i32_10);
  chr_1 = *(char *)(i32_7 + i32_10);
  *(int *)(u32_5 + i32_6) = i32_6;
  *(undefined2 *)(chr_1 + i32_6) = u32_3;
  i32_6 = i32_6 * i32_6;
  u32_5 = (int)u32_5 >> (u32_5 & 0xff);
  i32_10 = g_i32_08313ad8 + u32_5 + (uint)(0x53 < (uint)(int)chr_1) + unaff_r10;
  *(short *)(g_i32_08313a8c + i32_9) = (short)i32_10;
  u8_2 = *(byte *)(i32_7 + i32_10);
  *(int *)(u32_5 + i32_6) = i32_6;
  u32_5 = (int)u32_5 >> (u32_5 & 0xff);
  i32_9 = g_i32_08313af0 + u32_5 + (uint)(0x53 < u8_2) + unaff_r10;
  *(short *)(g_i32_08313aa4 + g_i32_08313af0) = (short)i32_9;
  chr_1 = *(char *)(i32_7 + i32_9);
  *(int *)(u32_5 + i32_6 * i32_6) = i32_6 * i32_6;
  u32_8 = (int)chr_1 + 0x5f;
  *(int *)(i32_11 + 0x44) = i32_7;
  i32_9 = g_i32_08313b30;
  u32_5 = (int)u32_5 >> (u32_5 & 0xff);
  i32_11 = u32_5 * ((int)(g_i32_08313b0c + u32_5 + (uint)(0x53 < u32_8) + unaff_r10) >>
                   (g_u32_08313ac0 & 0xff));
  i32_6 = (int)u32_5 >> (u32_5 & 0xff);
  i32_10 = i32_6 * ((int)(i32_11 + i32_6 + (uint)(0x53 < u32_8) + unaff_r10) >>
                   (g_u32_08313ad4 & 0xff));
  i32_11 = (int)*(short *)(*(short *)(i32_7 + i32_11) + i32_10);
  u32_4 = (undefined1)g_i32_08313ac8;
  *(undefined1 *)(i32_6 + g_i32_08313ac8) = u32_4;
  *(undefined1 *)(i32_6 + i32_10) = u32_4;
  u32_5 = g_u32_08313ad4;
  *(short *)(g_u32_08313ad4 * 2) = (short)i32_9;
  i32_9 = i32_9 * 2;
  u32_4 = (undefined1)u32_5;
  *(undefined1 *)(i32_6 + u32_5) = u32_4;
  *(undefined1 *)(i32_6 + i32_9) = u32_4;
                    /* WARNING: Could not recover jumptable at 0x083139e0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(i32_6,g_u32_08313aec,i32_11,(int)*(char *)(i32_11 + i32_9 + -0x4f));
  return;
}

