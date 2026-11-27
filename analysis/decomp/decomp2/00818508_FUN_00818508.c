// 00818508 FUN_00818508 size=78

void FUN_00818508(int param_1,PVOID param_2)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = *(int *)(*(int *)(param_1 + 4) + 8) + -1;
  if (-1 < iVar2) {
    do {
      piVar1 = (int *)FUN_00819334(*(undefined4 **)(param_1 + 4),iVar2);
      FUN_008180a4((int)piVar1,param_2);
      if (*(int *)(piVar1[3] + 8) == 0) {
        FUN_00803b84(piVar1);
        FUN_008191d4(*(int **)(param_1 + 4),iVar2);
      }
      iVar2 = iVar2 + -1;
    } while (iVar2 != -1);
  }
  return;
}

