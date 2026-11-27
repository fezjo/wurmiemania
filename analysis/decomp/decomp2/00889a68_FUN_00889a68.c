// 00889a68 FUN_00889a68 size=53

void FUN_00889a68(int *param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  
  iVar1 = FUN_00803d80(param_1,param_2,param_3);
  if (iVar1 != 0) {
    piVar2 = (int *)FUN_00803d80(param_1,extraout_EDX,extraout_ECX);
    piVar2 = (int *)FUN_00803d34(piVar2,(int)PTR_PTR_0087a1f8);
    FUN_00803d80(piVar2,extraout_EDX_00,extraout_ECX_00);
  }
  return;
}

