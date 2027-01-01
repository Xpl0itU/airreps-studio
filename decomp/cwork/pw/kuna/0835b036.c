unsigned int sub_835b036(int a0,int a1,int a2,int a3) // ternary
{
  int v1; // tmp
  unsigned int v2; // r0
  int v3; // r0
  
  v1 = (1 <= a3 - a0) ? a2 / 2 : -(a2 / 2); // branch-flip
  v3 = ((a3 - a0) * a1 + v1) / a2 + 0x40;
  v2 = UnsignedSaturate(v3,7);
  UnsignedDoesSaturate(v3,7);
  return v2 & 0xff;
}
