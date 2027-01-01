int sub_8274ef8(unsigned int a0) // return-dupe
{
  if (*(unsigned short *)(dat_8274f1c + 0x178) == a0)
    return dat_8274f1c + 0x174;
  if (*(unsigned short *)(dat_8274f1c + 0x184) != a0)
    return 0;
  return dat_8274f1c + 0x180;
}
