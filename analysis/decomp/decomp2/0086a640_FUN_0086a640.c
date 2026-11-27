// 0086a640 FUN_0086a640 size=65

int FUN_0086a640(int param_1,int *param_2)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = *(int *)(param_1 + 8);
  if (-1 < iVar3 + -1) {
    iVar2 = 0;
    do {
      uVar1 = FUN_00860638(param_2,(int *)(*(int *)(param_1 + 0x24) + iVar2 * 0xc));
      if ((char)uVar1 != '\0') {
        return iVar2;
      }
      iVar2 = iVar2 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  return -1;
}

