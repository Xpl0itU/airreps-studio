
void FUN_0003a72c(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  
  puVar1 = DAT_0003a714;
  if (*DAT_0003a710 == 0x20) {
    iVar2 = 0x1010;
  }
  else {
    iVar2 = 0x1010;
    piVar4 = DAT_0003a710;
    do {
      piVar4 = piVar4 + 1;
      iVar2 = iVar2 + 0x10;
    } while (*piVar4 != 0x20);
  }
  iVar3 = (*DAT_0003a720)(*DAT_0003a714,iVar2,0);
  puVar1[0x2a] = iVar3;
  if (iVar3 == 0) {
    (*DAT_0003a724)(DAT_0003a718,DAT_0003a71c,0xb8);
    iVar3 = puVar1[0x2a];
  }
  (*DAT_0003a728)(iVar3,0,iVar2);
  return;
}


