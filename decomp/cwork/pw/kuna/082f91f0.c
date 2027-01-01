void sub_82f91f0(void)
{
  int *v1; // r4
  int v2; // r0
  
  v1 = dat_82f9214;
  v2 = *dat_82f9214;
  if (!v2) {
    while (v2 = *v1, !v2) {
      sub_8309510(1);
    }
  }
  sub_8308e10(v2,0xffffffff); // tail-call
}
