// 0083c32c FUN_0083c32c size=44

undefined4 FUN_0083c32c(int *param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  if (param_1[0x28] != 0) {
    iVar1 = (**(code **)(*param_1 + 0x58))();
    uVar2 = FUN_00803d10((int *)param_1[0x28],iVar1);
    if ((char)uVar2 != '\0') {
      return CONCAT31((int3)((uint)uVar2 >> 8),1);
    }
  }
  return 0;
}

