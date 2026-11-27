// 0082dc9c FUN_0082dc9c size=140

void FUN_0082dc9c(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(*(int *)(param_1 + 0x10) + 8) + -1;
  if (-1 < iVar2) {
    do {
      iVar1 = FUN_0082c3cc(*(undefined4 **)(param_1 + 0x10),iVar2);
      if (param_2 == *(int *)(iVar1 + 8)) {
        FUN_008191d4(*(int **)(param_1 + 0x10),iVar2);
      }
      iVar2 = iVar2 + -1;
    } while (iVar2 != -1);
  }
  iVar2 = *(int *)(*(int *)(param_1 + 0x14) + 8) + -1;
  if (-1 < iVar2) {
    do {
      iVar1 = FUN_0082c3cc(*(undefined4 **)(param_1 + 0x14),iVar2);
      if (param_2 == *(int *)(iVar1 + 8)) {
        FUN_008191d4(*(int **)(param_1 + 0x14),iVar2);
      }
      iVar2 = iVar2 + -1;
    } while (iVar2 != -1);
  }
  iVar2 = *(int *)(*(int *)(param_1 + 0x18) + 8) + -1;
  if (-1 < iVar2) {
    do {
      iVar1 = FUN_0082c3cc(*(undefined4 **)(param_1 + 0x18),iVar2);
      if (param_2 == *(int *)(iVar1 + 8)) {
        FUN_008191d4(*(int **)(param_1 + 0x18),iVar2);
      }
      iVar2 = iVar2 + -1;
    } while (iVar2 != -1);
  }
  return;
}

