// 0088d550 FUN_0088d550 size=90

int FUN_0088d550(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int local_14;
  
  if (param_2 == 0) {
    local_14 = 0;
  }
  else {
    iVar1 = FUN_00804bf4(param_2);
    local_14 = iVar1 * (*(int *)(param_1 + 0x50) + *(int *)(param_1 + 0x48)) -
               *(int *)(param_1 + 0x48);
    iVar1 = FUN_00804bf4(param_2);
    if (0 < iVar1) {
      iVar3 = 1;
      do {
        iVar2 = FUN_0088d524(param_1,*(byte *)(param_2 + -1 + iVar3));
        local_14 = local_14 + iVar2;
        iVar3 = iVar3 + 1;
        iVar1 = iVar1 + -1;
      } while (iVar1 != 0);
    }
  }
  return local_14;
}

