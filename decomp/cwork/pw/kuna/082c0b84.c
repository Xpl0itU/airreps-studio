unsigned int sub_82c0b84(unsigned int a0,unsigned int a1,unsigned int a2,unsigned int a3) // return-dupe x9
{
  unsigned int v1; // r3
  
  if (a0 == 0x1d)
    return 0xd;
  if (0x1e <= a0) { // branch-flip
    v1 = a0 - 0x36 & 0xff;
    if (v1 <= 7) {
      v1 = 0x82c0bcc;
      switch(a0 - 0x36) {
        case 0:
          return 0x26;
        case 1:
          return 0x37;
        case 6:
          return 0x2c;
        case 7:
          return 0x3d;
        
      }
    }
  }
  else {
    if (a0 == 7)
      return 2;
    v1 = a3; // branch-flip
    if (8 <= a0) {
      if (a0 == 0x17)
        return 7;
      if (a0 == 0x1c)
        return 0xc;
    }
    else {
      if (a0 == 5)
        return 0;
      if (a0 == 6)
        return 1;
    }
  }
  sub_8267dd4(dat_82c0c0c,dat_82c0c08,0x32b,v1,a3);
  return 0;
}
