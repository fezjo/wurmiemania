// 0085f71c FUN_0085f71c size=54

void FUN_0085f71c(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = *(int *)(*(int *)(param_1 + 0x34) + 8);
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      piVar1 = (int *)FUN_00819334(*(undefined4 **)(param_1 + 0x34),iVar3);
      FUN_00840888(*(int **)(param_1 + 0x3c));
      FUN_0085dc98(piVar1);
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return;
}

