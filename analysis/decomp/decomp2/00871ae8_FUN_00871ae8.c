// 00871ae8 FUN_00871ae8 size=37

void FUN_00871ae8(int param_1,undefined1 param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(param_1 + 0x10);
  if (iVar1 < 0) {
    iVar1 = iVar1 + 3;
  }
  iVar1 = iVar1 >> 2;
  if (-1 < iVar1 + -1) {
    iVar2 = 0;
    do {
      *(undefined1 *)(*(int *)(param_1 + 4) + 3 + iVar2 * 4) = param_2;
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return;
}

