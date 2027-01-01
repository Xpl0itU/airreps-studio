void sub_81ff7fc(unsigned int a0,unsigned int a1,unsigned int a2)
{
  int *v1; // r6
  void (*v2)(unsigned int,unsigned int,unsigned int); // r3
  int v3; // r4
  
  v1 = dat_81ff82c;
  for (v3 = 0; v3 != 7; v3 = v3 + 1) {
    v2 = *(void (**)(unsigned int,unsigned int,unsigned int))(*v1 + (v3 + 0x24) * 4);
    if (v2)
      (*v2)(a0,a1,a2);
  }
}
