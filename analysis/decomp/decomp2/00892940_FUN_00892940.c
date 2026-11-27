// 00892940 FUN_00892940 size=72

undefined4 FUN_00892940(int *param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = FUN_0081a0a0(param_1[0x13]);
  if (-1 < iVar1 + -1) {
    iVar3 = 0;
    iVar4 = iVar1;
    do {
      iVar1 = FUN_008925b0(param_1[0x13],iVar3);
      if (*(char *)(iVar1 + 0x3d) == '\0') {
        uVar2 = FUN_008925b0(param_1[0x13],iVar3);
        iVar1 = (**(code **)(*param_1 + 0x40))(param_1,uVar2,1);
      }
      iVar3 = iVar3 + 1;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  return CONCAT31((int3)((uint)iVar1 >> 8),1);
}

