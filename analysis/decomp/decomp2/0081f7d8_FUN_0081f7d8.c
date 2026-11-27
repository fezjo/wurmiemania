// 0081f7d8 FUN_0081f7d8 size=77

int FUN_0081f7d8(char *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = *(int *)(*(int *)(*(int *)(param_4 + -4) + 0x30) + 8);
  if (-1 < iVar3 + -1) {
    iVar4 = 0;
    do {
      iVar1 = FUN_00819334(*(undefined4 **)(*(int *)(param_4 + -4) + 0x30),iVar4);
      uVar2 = FUN_008089d4(*(char **)(iVar1 + 8),param_1);
      if ((char)uVar2 != '\0') {
        return iVar1;
      }
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  return 0;
}

