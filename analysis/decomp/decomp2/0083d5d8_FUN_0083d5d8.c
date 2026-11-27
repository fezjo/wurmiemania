// 0083d5d8 FUN_0083d5d8 size=64

void FUN_0083d5d8(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = FUN_0083d5b8(param_1);
  if (-1 < iVar1 + -1) {
    iVar3 = 0;
    do {
      iVar2 = FUN_0083d57c(param_1,iVar3);
      (**(code **)(iVar2 + 0x38))(*(undefined4 *)(iVar2 + 0x3c),param_2);
      if (*(int *)(param_2 + 0xc) != 0) {
        return;
      }
      iVar3 = iVar3 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return;
}

