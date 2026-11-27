// 0085d078 FUN_0085d078 size=113

void FUN_0085d078(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  uVar1 = FUN_0085ccb4(param_1);
  if ((char)uVar1 != '\0') {
    *(undefined1 *)(param_1 + 0x3c) = 0;
    if (*(int *)(*(int *)(param_1 + 0x4c) + 0x90) != 0) {
      (**(code **)(**(int **)(*(int *)(param_1 + 0x4c) + 0x90) + 0x20))();
    }
    if (*(int *)(*(int *)(param_1 + 0x50) + 0x90) != 0) {
      (**(code **)(**(int **)(*(int *)(param_1 + 0x50) + 0x90) + 0x20))();
    }
  }
  iVar2 = FUN_0085cd38(param_1);
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    do {
      iVar3 = FUN_0085cd40(param_1,iVar4);
      FUN_0085d078(iVar3);
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return;
}

