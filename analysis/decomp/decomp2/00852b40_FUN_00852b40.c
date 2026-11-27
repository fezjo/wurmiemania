// 00852b40 FUN_00852b40 size=43

undefined4 FUN_00852b40(int *param_1)

{
  int iVar1;
  int iVar2;
  
  if (param_1[0x28] == 0) {
    iVar1 = (**(code **)(*param_1 + 0x58))();
    iVar2 = FUN_00803acc(param_1);
    if (iVar1 == iVar2) {
      return CONCAT31((int3)((uint)iVar2 >> 8),1);
    }
  }
  return 0;
}

