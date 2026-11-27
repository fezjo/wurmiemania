// 008180a4 FUN_008180a4 size=162

void FUN_008180a4(int param_1,PVOID param_2)

{
  LPCVOID pvVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar3 = *(int *)(*(int *)(param_1 + 0xc) + 8) + -1;
  if (-1 < iVar3) {
    do {
      pvVar1 = (LPCVOID)FUN_00819334(*(undefined4 **)(param_1 + 0xc),iVar3);
      uVar2 = FUN_00818084(pvVar1,param_2);
      if ((char)uVar2 != '\0') {
        FUN_008191d4(*(int **)(param_1 + 0xc),iVar3);
      }
      iVar3 = iVar3 + -1;
    } while (iVar3 != -1);
  }
  iVar3 = *(int *)(*(int *)(param_1 + 4) + 8) + -1;
  if (-1 < iVar3) {
    do {
      pvVar1 = (LPCVOID)FUN_00819334(*(undefined4 **)(param_1 + 4),iVar3);
      uVar2 = FUN_00818084(pvVar1,param_2);
      if ((char)uVar2 != '\0') {
        FUN_008191d4(*(int **)(param_1 + 4),iVar3);
      }
      iVar3 = iVar3 + -1;
    } while (iVar3 != -1);
  }
  iVar3 = (**(code **)(**(int **)(param_1 + 8) + 0x14))();
  iVar3 = iVar3 + -1;
  if (-1 < iVar3) {
    do {
      pvVar1 = (LPCVOID)(**(code **)(**(int **)(param_1 + 8) + 0x18))(*(int **)(param_1 + 8),iVar3);
      uVar2 = FUN_00818084(pvVar1,param_2);
      if ((char)uVar2 != '\0') {
        (**(code **)(**(int **)(param_1 + 8) + 0x48))(*(int **)(param_1 + 8),iVar3);
      }
      iVar3 = iVar3 + -1;
    } while (iVar3 != -1);
  }
  return;
}

