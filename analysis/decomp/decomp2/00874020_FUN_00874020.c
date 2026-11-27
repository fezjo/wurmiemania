// 00874020 FUN_00874020 size=61

void FUN_00874020(undefined4 *param_1,int *param_2)

{
  bool bVar1;
  int iVar2;
  
  iVar2 = FUN_00804bf4((int)param_1);
  bVar1 = FUN_0080d018(&DAT_00874068,(undefined *)param_1,iVar2 + -1);
  if (bVar1) {
    FUN_00804c40(param_2,param_1,(undefined4 *)&DAT_00874068);
    return;
  }
  FUN_00804988(param_2,param_1);
  return;
}

