// 0083c15c FUN_0083c15c size=54

void FUN_0083c15c(int *param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 extraout_ECX;
  
  FUN_00821edc((int)param_1);
  iVar1 = (**(code **)(*param_1 + 0x3c))();
  if (iVar1 != 0) {
    uVar2 = (**(code **)(*param_1 + 0x3c))();
    FUN_00803d80(param_1,uVar2,CONCAT31((int3)((uint)extraout_ECX >> 8),1));
  }
  FUN_00839710((int)param_1);
  return;
}

