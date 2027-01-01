void sub_834ec1c(unsigned int a0,char a1,char a2)
{
  unsigned char v1; // tmp
  int v2; // r3
  
  v2 = dat_834ec48;
  v1 = *(unsigned char *)(dat_834ec48 + 0x42);
  while (a2 = a2 + '\xff', a2 != '\xff') {
    if ((!*(char *)(v2 + (unsigned int)(unsigned char)(a2 + a1) + 0x44)) || (v1 == a0))
      *(char *)(v2 + (unsigned int)(unsigned char)(a2 + a1) + 0x44) = a0;
  }
}
