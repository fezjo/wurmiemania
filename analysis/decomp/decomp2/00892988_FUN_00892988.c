// 00892988 FUN_00892988 size=70

void FUN_00892988(int *param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  
  iVar1 = FUN_0081a0a0(param_1[0x13]);
  if (-1 < iVar1 + -1) {
    iVar4 = 0;
    do {
      iVar2 = FUN_008925b0(param_1[0x13],iVar4);
      if (*(char *)(iVar2 + 0x3d) == '\0') {
        uVar3 = FUN_008925b0(param_1[0x13],iVar4);
        (**(code **)(*param_1 + 0x40))(param_1,uVar3,0);
      }
      iVar4 = iVar4 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return;
}

