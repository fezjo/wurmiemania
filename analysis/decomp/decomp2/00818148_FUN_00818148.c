// 00818148 FUN_00818148 size=73

void FUN_00818148(int param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  if (*(int *)(param_1 + 0x20) != param_2) {
    *(int *)(param_1 + 0x20) = param_2;
    iVar4 = *(int *)(*(int *)(param_1 + 4) + 8);
    if (-1 < iVar4 + -1) {
      iVar3 = 0;
      do {
        iVar1 = FUN_00819334(*(undefined4 **)(param_1 + 4),iVar3);
        uVar2 = FUN_00817f80(iVar1,param_2);
        *(char *)(iVar1 + 0x10) = (char)uVar2;
        iVar3 = iVar3 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
  }
  return;
}

