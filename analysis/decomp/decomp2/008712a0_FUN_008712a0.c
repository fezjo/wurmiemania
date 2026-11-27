// 008712a0 FUN_008712a0 size=31

void FUN_008712a0(uint *param_1,uint *param_2,int param_3)

{
  uint uVar1;
  
  if (0 < param_3) {
    do {
      uVar1 = *param_1;
      *param_2 = uVar1 >> 0x10 & 0xff | uVar1 & 0xff00 | (uVar1 & 0xff) << 0x10 |
                 (uint)*(byte *)((int)param_1 + 3) << 0x18;
      param_1 = param_1 + 1;
      param_2 = param_2 + 1;
      param_3 = param_3 + -1;
    } while (param_3 != 0);
  }
  return;
}

