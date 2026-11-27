// 00875858 FUN_00875858 size=56

void FUN_00875858(int *param_1)

{
  int *piVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  
  piVar1 = (int *)param_1[0xe];
  if (piVar1[2] == 0) {
    piVar1[5] = (int)param_1;
    piVar1[4] = (int)&LAB_00875a84;
    piVar1[7] = (int)param_1;
    piVar1[6] = (int)&LAB_00875a74;
    FUN_0086e3d4(piVar1);
    FUN_00803d80(param_1,extraout_EDX,extraout_ECX);
    *(undefined1 *)((int)param_1 + 0x45) = 1;
  }
  return;
}

