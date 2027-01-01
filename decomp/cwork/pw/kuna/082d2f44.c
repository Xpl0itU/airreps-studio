void sub_82d2f44(int *a0,void *a1,unsigned int a2,unsigned int a3)
{
  unsigned int *v1; // r2
  int v2; // r2
  int v3; // r3
  
  if (!a1)
    sub_8267dd4(dat_82d2f7c,dat_82d2f78,0xac,a3,a3);
  v1 = ((unsigned int **)a1)[-1];
  *(unsigned int **)(((int *)a1)[-2] + 4) = v1;
  *v1 = ((unsigned int *)a1)[-2];
  v3 = (int)a1 + -8;
  ((int *)a1)[-2] = v3;
  ((int *)a1)[-1] = v3;
  v2 = *a0;
  ((int *)a1)[-2] = v2;
  ((int **)a1)[-1] = a0;
  *(int *)(v2 + 4) = v3;
  *a0 = v3;
}
