// 0081c344 FUN_0081c344 size=61

uint FUN_0081c344(int param_1,undefined4 *param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = FUN_00804bf4(*(int *)(param_1 + 4));
  uVar2 = iVar1 - *(int *)(param_1 + 8);
  if ((int)param_3 < (int)uVar2) {
    uVar2 = param_3;
  }
  iVar1 = thunk_FUN_00804e00((int *)(param_1 + 4));
  FUN_00802944((undefined4 *)(iVar1 + *(int *)(param_1 + 8)),param_2,uVar2);
  *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + uVar2;
  return uVar2;
}

