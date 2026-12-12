/* Ghidra decompilation of flash 0x0830C4AE (FUN_0830c4ae) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

/* WARNING: Control flow encountered bad instruction data */

void FUN_0830c4ae(undefined1 *param_1)

{
  *(undefined1 **)((int)param_1 * 2) = param_1;
  *param_1 = (char)param_1;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

