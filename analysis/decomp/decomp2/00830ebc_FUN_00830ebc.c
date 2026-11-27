// 00830ebc FUN_00830ebc size=88

void FUN_00830ebc(int *param_1,UINT *param_2,undefined4 param_3)

{
  UINT UVar1;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_a4 [128];
  undefined4 uVar2;
  
  if (*param_2 == 0x113) {
    uVar2 = *in_FS_OFFSET;
    *in_FS_OFFSET = auStackY_a4 + 0x84;
    FUN_00803d80(param_1,param_2,param_3);
    *in_FS_OFFSET = uVar2;
  }
  else {
    UVar1 = DefWindowProcA((HWND)param_1[0xd],*param_2,param_2[1],param_2[2]);
    param_2[3] = UVar1;
  }
  return;
}

