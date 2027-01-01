void sub_83139d0(int a0,int a1,int a2)
{
  int v1; // r6
  void *v2; // r11
  
  *(char *)(a0 + a1) = a1;
  *(char *)(a0 + v1 * 2) = a1;
  (*(void (*)(int,unsigned int,int,int))v2)(a0,dat_8313aec,a2,(int)(signed char)*(char *)(a2 + v1 * 2 + -0x4f)); // jump-as-call
}
