// 00839430 FUN_00839430 size=123

void FUN_00839430(int *param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  
  if (param_2 == 0) {
    FUN_00803b84((int *)param_1[0x1b]);
    param_1[0x1b] = 0;
    param_1[0x14] = param_1[0x14] & 0xffff7fff;
  }
  else {
    param_1[0x14] = param_1[0x14] | 0x8000;
    if (param_1[0x1b] == 0) {
      iVar1 = FUN_00803d80(param_1,param_2,param_3);
      iVar1 = (**(code **)(iVar1 + 0x14))(iVar1,1,param_1);
      param_1[0x1b] = iVar1;
    }
    (**(code **)(*(int *)param_1[0x1b] + 0xc))((int *)param_1[0x1b],param_2);
    iVar1 = param_1[0x1b];
    *(int **)(iVar1 + 0xc) = param_1;
    *(undefined1 **)(iVar1 + 8) = &LAB_0083c070;
    FUN_00803d80(param_1,param_2,
                 CONCAT31((int3)((uint)extraout_ECX >> 8),(*(byte *)(param_2 + 0x1c) & 1) != 0));
    FUN_00821b5c(param_2,(int)param_1,extraout_ECX_00);
  }
  return;
}

