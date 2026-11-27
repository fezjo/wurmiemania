// 00871264 FUN_00871264 size=58

void FUN_00871264(uint *param_1,uint *param_2,int param_3)

{
  uint uVar1;
  
  if (0 < param_3) {
    while (param_3 = param_3 + -1, param_3 != 0) {
      uVar1 = *param_1 << 8;
      *param_2 = (*param_1 & 0xffffff) >> 0x10 | (uVar1 & 0xff0000) >> 8 | (uVar1 & 0xff00) << 8 |
                 0xff000000;
      param_1 = (uint *)((int)param_1 + 3);
      param_2 = param_2 + 1;
    }
    uVar1 = CONCAT31((uint3)(byte)*param_1,0xff);
    *param_2 = (uint)(*(ushort *)((int)param_1 + 1) >> 8) |
               (*(ushort *)((int)param_1 + 1) & 0xff) << 8 | (uVar1 & 0xff00) << 8 | uVar1 << 0x18;
  }
  return;
}

