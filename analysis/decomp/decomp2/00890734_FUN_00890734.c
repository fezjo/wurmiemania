// 00890734 FUN_00890734 size=43

int FUN_00890734(int *param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = FUN_00890658(param_1[3]);
  iVar3 = uVar1 * *(int *)(param_1[3] + 0xc);
  if (iVar3 < 1) {
    return 0;
  }
  iVar2 = (**(code **)(*param_1 + 0x20))();
  return iVar2 / iVar3;
}

