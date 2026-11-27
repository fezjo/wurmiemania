// 00893748 FUN_00893748 size=50

void FUN_00893748(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = *(int *)(*(int *)(param_1 + 0x30) + 8);
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      iVar1 = FUN_00819334(*(undefined4 **)(param_1 + 0x30),iVar3);
      *(undefined4 *)(iVar1 + 0xc) = 0;
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  (**(code **)(**(int **)(param_1 + 0x30) + 8))();
  return;
}

