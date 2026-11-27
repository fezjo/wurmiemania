// 0089496c FUN_0089496c size=32

void FUN_0089496c(int param_1)

{
  int iVar1;
  int *piVar2;
  
  while (piVar2 = *(int **)(param_1 + 4), piVar2 != (int *)0x0) {
    iVar1 = piVar2[1];
    FUN_00803b84(piVar2);
    *(int *)(param_1 + 4) = iVar1;
  }
  *(undefined4 *)(param_1 + 8) = 0;
  return;
}

