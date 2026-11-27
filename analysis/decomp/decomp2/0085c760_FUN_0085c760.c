// 0085c760 FUN_0085c760 size=68

void FUN_0085c760(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  uVar1 = FUN_0085ccb4(param_1);
  if (((char)uVar1 != '\0') && (*(int *)(param_1 + 0x44) == -1)) {
    FUN_0085cff8(param_1);
  }
  iVar2 = FUN_0085cd38(param_1);
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    do {
      iVar3 = FUN_0085cd40(param_1,iVar4);
      FUN_0085c7cc(iVar3);
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return;
}

