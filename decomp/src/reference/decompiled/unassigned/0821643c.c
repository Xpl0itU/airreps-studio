/* fn_0821643c — flash 0x0821643C, S865 CM4 app segment (Ghidra readable-C tier, NOT byte-verified).
 *
 * Largest decompiled function in the set (600 B, 3 args). Identity not yet established; Ghidra reports many PIC-construction warnings, so treat the body as approximate. Header records the signature and callees only.
 * Naming: [confidence: unresolved] — see decomp/STYLE.md. Locals use
 * the STYLE.md scheme (argN = AAPCS argument N; u32_N/i32_N/...
 * typed locals; stack_<t>_<off> keeps its stack offset;
 * g_<t>_<addr> keeps its global's address). Address-bearing
 * identifiers (DAT_/LAB_/func_0x callees) are annotations and
 * are never renamed. Cleanup is rename/comment-only, proven by
 * tools/rename_only_check.py; the Ghidra original header and
 * warnings follow below.
 * Structure note (Task Q): the body below keeps its Ghidra-export
 * shape on purpose. At 600 bytes this is the largest Ghidra export in the set and its identity is unresolved (names.json: fn_0821643c); it calls unproven callees and reads absolute globals. Restructuring a body this size without an equivalence proof would manufacture confidence the programme does not have.
 * Per the gate rule (STYLE.md), a restructured body is adopted only
 * with a passed equivalence proof; until one exists, rename/comment
 * cleanup is as far as this file goes.
 */
/* Ghidra decompilation of flash 0x0821643C (fn_0821643c) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

/* WARNING: Possible PIC construction at 0x08216486: Changing call to branch */
/* WARNING: Possible PIC construction at 0x082164f2: Changing call to branch */
/* WARNING: Possible PIC construction at 0x08216fb0: Changing call to branch */
/* WARNING: Possible PIC construction at 0x0822267e: Changing call to branch */
/* WARNING: Possible PIC construction at 0x082226a2: Changing call to branch */
/* WARNING: Possible PIC construction at 0x0822216c: Changing call to branch */
/* WARNING: Possible PIC construction at 0x08222198: Changing call to branch */
/* WARNING: Possible PIC construction at 0x0821709e: Changing call to branch */
/* WARNING: Possible PIC construction at 0x08216650: Changing call to branch */
/* WARNING: Possible PIC construction at 0x08217278: Changing call to branch */
/* WARNING: Possible PIC construction at 0x08217290: Changing call to branch */
/* WARNING: Possible PIC construction at 0x0821710c: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x08217294) */
/* WARNING: Removing unreachable block (ram,0x0821727c) */
/* WARNING: Removing unreachable block (ram,0x08216654) */
/* WARNING: Removing unreachable block (ram,0x082170a2) */
/* WARNING: Removing unreachable block (ram,0x0822219c) */
/* WARNING: Removing unreachable block (ram,0x08222170) */
/* WARNING: Removing unreachable block (ram,0x082226a6) */
/* WARNING: Removing unreachable block (ram,0x08222682) */
/* WARNING: Removing unreachable block (ram,0x08216fb4) */
/* WARNING: Removing unreachable block (ram,0x08217026) */
/* WARNING: Removing unreachable block (ram,0x0821705e) */
/* WARNING: Removing unreachable block (ram,0x08217064) */
/* WARNING: Removing unreachable block (ram,0x0821708c) */
/* WARNING: Removing unreachable block (ram,0x08217092) */
/* WARNING: Removing unreachable block (ram,0x08217066) */
/* WARNING: Removing unreachable block (ram,0x08217082) */
/* WARNING: Removing unreachable block (ram,0x0821706c) */
/* WARNING: Removing unreachable block (ram,0x08217072) */
/* WARNING: Removing unreachable block (ram,0x082170b0) */
/* WARNING: Removing unreachable block (ram,0x082170c0) */
/* WARNING: Removing unreachable block (ram,0x0821702c) */
/* WARNING: Removing unreachable block (ram,0x08217032) */
/* WARNING: Removing unreachable block (ram,0x0821703c) */
/* WARNING: Removing unreachable block (ram,0x082170c8) */
/* WARNING: Removing unreachable block (ram,0x08217094) */
/* WARNING: Removing unreachable block (ram,0x082170a8) */
/* WARNING: Removing unreachable block (ram,0x082170ac) */
/* WARNING: Removing unreachable block (ram,0x0821713c) */
/* WARNING: Removing unreachable block (ram,0x08217146) */
/* WARNING: Removing unreachable block (ram,0x082170d0) */
/* WARNING: Removing unreachable block (ram,0x082170c2) */
/* WARNING: Removing unreachable block (ram,0x0821714a) */
/* WARNING: Removing unreachable block (ram,0x082170f2) */
/* WARNING: Removing unreachable block (ram,0x082170fc) */
/* WARNING: Removing unreachable block (ram,0x082170dc) */
/* WARNING: Removing unreachable block (ram,0x082170e4) */
/* WARNING: Removing unreachable block (ram,0x082170ea) */
/* WARNING: Removing unreachable block (ram,0x082170ee) */
/* WARNING: Removing unreachable block (ram,0x082170e6) */
/* WARNING: Removing unreachable block (ram,0x082170d4) */
/* WARNING: Removing unreachable block (ram,0x08217100) */
/* WARNING: Removing unreachable block (ram,0x08217108) */
/* WARNING: Removing unreachable block (ram,0x08216fbc) */
/* WARNING: Removing unreachable block (ram,0x0821714c) */
/* WARNING: Removing unreachable block (ram,0x082171a8) */
/* WARNING: Removing unreachable block (ram,0x082171ae) */
/* WARNING: Removing unreachable block (ram,0x082171e6) */
/* WARNING: Removing unreachable block (ram,0x082171ec) */
/* WARNING: Removing unreachable block (ram,0x082171b0) */
/* WARNING: Removing unreachable block (ram,0x082171d2) */
/* WARNING: Removing unreachable block (ram,0x082171da) */
/* WARNING: Removing unreachable block (ram,0x082171e4) */
/* WARNING: Removing unreachable block (ram,0x0821709a) */
/* WARNING: Removing unreachable block (ram,0x082171b6) */
/* WARNING: Removing unreachable block (ram,0x082171be) */
/* WARNING: Removing unreachable block (ram,0x082171c8) */
/* WARNING: Removing unreachable block (ram,0x082171ce) */
/* WARNING: Removing unreachable block (ram,0x08217152) */
/* WARNING: Removing unreachable block (ram,0x08217158) */
/* WARNING: Removing unreachable block (ram,0x08217162) */
/* WARNING: Removing unreachable block (ram,0x08217296) */
/* WARNING: Removing unreachable block (ram,0x082172a0) */
/* WARNING: Removing unreachable block (ram,0x082170c4) */
/* WARNING: Removing unreachable block (ram,0x082171f4) */
/* WARNING: Removing unreachable block (ram,0x082171fe) */
/* WARNING: Removing unreachable block (ram,0x082170b4) */
/* WARNING: Removing unreachable block (ram,0x082170b6) */
/* WARNING: Removing unreachable block (ram,0x08217258) */
/* WARNING: Removing unreachable block (ram,0x08217262) */
/* WARNING: Removing unreachable block (ram,0x08217200) */
/* WARNING: Removing unreachable block (ram,0x0821720c) */
/* WARNING: Removing unreachable block (ram,0x08217210) */
/* WARNING: Removing unreachable block (ram,0x08217216) */
/* WARNING: Removing unreachable block (ram,0x08217280) */
/* WARNING: Removing unreachable block (ram,0x0821728a) */
/* WARNING: Removing unreachable block (ram,0x0821721e) */
/* WARNING: Removing unreachable block (ram,0x0821728c) */
/* WARNING: Removing unreachable block (ram,0x08217126) */
/* WARNING: Removing unreachable block (ram,0x0821712e) */
/* WARNING: Removing unreachable block (ram,0x08216fc4) */
/* WARNING: Removing unreachable block (ram,0x08216fca) */
/* WARNING: Removing unreachable block (ram,0x08217004) */
/* WARNING: Removing unreachable block (ram,0x0821700c) */
/* WARNING: Removing unreachable block (ram,0x08216fd0) */
/* WARNING: Removing unreachable block (ram,0x0821701a) */
/* WARNING: Removing unreachable block (ram,0x08217020) */
/* WARNING: Removing unreachable block (ram,0x08217022) */
/* WARNING: Removing unreachable block (ram,0x0821700e) */
/* WARNING: Removing unreachable block (ram,0x08216f1c) */
/* WARNING: Removing unreachable block (ram,0x0822217c) */
/* WARNING: Removing unreachable block (ram,0x08222192) */
/* WARNING: Removing unreachable block (ram,0x08222188) */
/* WARNING: Removing unreachable block (ram,0x0822218a) */
/* WARNING: Removing unreachable block (ram,0x08216fd6) */
/* WARNING: Removing unreachable block (ram,0x08216fdc) */
/* WARNING: Removing unreachable block (ram,0x08217088) */
/* WARNING: Removing unreachable block (ram,0x08216fe4) */
/* WARNING: Removing unreachable block (ram,0x08216fe6) */
/* WARNING: Removing unreachable block (ram,0x08216fee) */
/* WARNING: Removing unreachable block (ram,0x08217000) */
/* WARNING: Removing unreachable block (ram,0x082164f6) */
/* WARNING: Removing unreachable block (ram,0x082164fc) */
/* WARNING: Removing unreachable block (ram,0x08216502) */
/* WARNING: Removing unreachable block (ram,0x0821648a) */
/* WARNING: Removing unreachable block (ram,0x082165d2) */
/* WARNING: Removing unreachable block (ram,0x082165da) */
/* WARNING: Removing unreachable block (ram,0x08216656) */
/* WARNING: Removing unreachable block (ram,0x08216666) */
/* WARNING: Removing unreachable block (ram,0x0821666a) */
/* WARNING: Removing unreachable block (ram,0x0821666e) */
/* WARNING: Removing unreachable block (ram,0x0821665c) */
/* WARNING: Removing unreachable block (ram,0x082165de) */
/* WARNING: Removing unreachable block (ram,0x082165e2) */
/* WARNING: Removing unreachable block (ram,0x0821660a) */
/* WARNING: Removing unreachable block (ram,0x08216610) */
/* WARNING: Removing unreachable block (ram,0x08216690) */
/* WARNING: Removing unreachable block (ram,0x0821661c) */
/* WARNING: Removing unreachable block (ram,0x08216680) */
/* WARNING: Removing unreachable block (ram,0x0821668c) */
/* WARNING: Removing unreachable block (ram,0x08216622) */
/* WARNING: Removing unreachable block (ram,0x08216632) */
/* WARNING: Removing unreachable block (ram,0x08216634) */
/* WARNING: Removing unreachable block (ram,0x08216646) */
/* WARNING: Removing unreachable block (ram,0x08216492) */
/* WARNING: Removing unreachable block (ram,0x08216498) */
/* WARNING: Removing unreachable block (ram,0x0821649e) */
/* WARNING: Removing unreachable block (ram,0x082164be) */
/* WARNING: Removing unreachable block (ram,0x082164cc) */
/* WARNING: Removing unreachable block (ram,0x082164d4) */
/* WARNING: Removing unreachable block (ram,0x0821651c) */
/* WARNING: Removing unreachable block (ram,0x08216530) */
/* WARNING: Removing unreachable block (ram,0x0821653e) */
/* WARNING: Removing unreachable block (ram,0x08216560) */
/* WARNING: Removing unreachable block (ram,0x082165cc) */
/* WARNING: Removing unreachable block (ram,0x08216562) */
/* WARNING: Removing unreachable block (ram,0x0821656a) */
/* WARNING: Removing unreachable block (ram,0x0821656c) */
/* WARNING: Removing unreachable block (ram,0x08216572) */
/* WARNING: Removing unreachable block (ram,0x08216576) */
/* WARNING: Removing unreachable block (ram,0x08216584) */
/* WARNING: Removing unreachable block (ram,0x0821658a) */
/* WARNING: Removing unreachable block (ram,0x08216594) */
/* WARNING: Removing unreachable block (ram,0x082165ac) */
/* WARNING: Removing unreachable block (ram,0x082165b2) */
/* WARNING: Removing unreachable block (ram,0x082165bc) */
/* WARNING: Removing unreachable block (ram,0x082164da) */
/* WARNING: Removing unreachable block (ram,0x082164e2) */
/* WARNING: Removing unreachable block (ram,0x082164ec) */
/* WARNING: Removing unreachable block (ram,0x08216f7c) */
/* WARNING: Removing unreachable block (ram,0x08216f96) */
/* WARNING: Removing unreachable block (ram,0x08216f88) */
/* WARNING: Removing unreachable block (ram,0x08217110) */
/* WARNING: Removing unreachable block (ram,0x082170a4) */
/* WARNING: Removing unreachable block (ram,0x08217078) */
/* WARNING: Removing unreachable block (ram,0x08222148) */
/* WARNING: Removing unreachable block (ram,0x08222166) */
/* WARNING: Removing unreachable block (ram,0x08222156) */
/* WARNING: Removing unreachable block (ram,0x0822215c) */
/* WARNING: Removing unreachable block (ram,0x08222658) */
/* WARNING: Removing unreachable block (ram,0x082226a8) */
/* WARNING: Removing unreachable block (ram,0x08222692) */
/* WARNING: Removing unreachable block (ram,0x08222672) */
/* WARNING: Removing unreachable block (ram,0x08222696) */
/* WARNING: Removing unreachable block (ram,0x08222678) */
/* WARNING: Recovered jumptable eliminated as dead code */

void fn_0821643c(int arg1,undefined4 arg2,undefined4 arg3)

{
  int i32_1;
  int i32_2;
  
  i32_1 = func_0x082186b0();
  i32_2 = *(int *)(i32_1 + 4);
  if ((i32_2 != 0) && (*(char *)(i32_1 + 8) == arg1)) {
                    /* WARNING: Could not recover jumptable at 0x08309268. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*g_str_0830926c)(g_u32_08216698,g_u32_08216694,8,arg2,arg3,i32_2,*(undefined4 *)(i32_2 + 0xc),
                     *(undefined4 *)(*(int *)(i32_2 + 0x18) + 4),*(undefined1 *)(i32_2 + 0x4c),
                     *(undefined1 *)(i32_2 + 0x5c),*(undefined2 *)(i32_2 + 0x5a));
    return;
  }
  return;
}

