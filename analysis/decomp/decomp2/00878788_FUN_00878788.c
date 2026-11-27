// 00878788 FUN_00878788 size=43

int FUN_00878788(undefined4 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = FUN_00804bf4(param_2);
  iVar3 = iVar1;
  if (0 < iVar1) {
    iVar2 = 1;
    do {
      iVar3 = (uint)*(byte *)(param_2 + -1 + iVar2) + iVar3 * 2;
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return iVar3;
}

