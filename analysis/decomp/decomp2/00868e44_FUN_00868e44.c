// 00868e44 FUN_00868e44 size=36

void FUN_00868e44(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0xc);
  while (iVar1 = iVar1 + -1, -1 < iVar1) {
    if (iVar1 < *(int *)(param_1 + 0xc)) {
      FUN_00803b84(*(int **)(*(int *)(param_1 + 8) + iVar1 * 4));
    }
  }
  return;
}

