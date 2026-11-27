// 00871a98 FUN_00871a98 size=79

void FUN_00871a98(int param_1,undefined4 param_2,undefined4 param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = *(int *)(param_1 + 0x10);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 3;
  }
  iVar2 = iVar2 >> 2;
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      iVar1 = *(int *)(param_1 + 4);
      if ((param_4 & 0xffffff) == (*(uint *)(iVar1 + iVar3 * 4) & 0xffffff)) {
        *(undefined1 *)(iVar1 + 3 + iVar3 * 4) = 0;
      }
      else {
        *(undefined1 *)(iVar1 + 3 + iVar3 * 4) = 0xff;
      }
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return;
}

