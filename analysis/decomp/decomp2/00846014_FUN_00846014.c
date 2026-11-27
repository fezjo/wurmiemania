// 00846014 FUN_00846014 size=47

void FUN_00846014(int param_1,int *param_2,int param_3)

{
  int iVar1;
  
  iVar1 = FUN_00819390(*(int *)(param_1 + 0x30),(int)param_2);
  if (-1 < iVar1) {
    iVar1 = FUN_00803d34(param_2,(int)PTR_PTR_00845800);
    FUN_00845d98(iVar1,param_3);
  }
  return;
}

