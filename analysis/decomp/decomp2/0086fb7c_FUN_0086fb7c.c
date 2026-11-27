// 0086fb7c FUN_0086fb7c size=60

void FUN_0086fb7c(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = *(int *)(*(int *)(param_1 + 8) + 8);
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    do {
      piVar1 = (int *)FUN_00819334(*(undefined4 **)(param_1 + 8),iVar3);
      piVar1[1] = 0;
      FUN_00803b84(piVar1);
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  (**(code **)(**(int **)(param_1 + 8) + 8))();
  *(undefined4 *)(param_1 + 0xc) = 0;
  return;
}

