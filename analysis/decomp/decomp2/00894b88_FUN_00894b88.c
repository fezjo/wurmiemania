// 00894b88 FUN_00894b88 size=47

void FUN_00894b88(int param_1)

{
  int *piVar1;
  
  piVar1 = *(int **)(param_1 + 4);
  if (piVar1 != (int *)0x0) {
    if (piVar1[1] == 0) {
      *(undefined4 *)(param_1 + 4) = 0;
      FUN_00803b84(*(int **)(param_1 + 8));
      *(undefined4 *)(param_1 + 8) = 0;
    }
    else {
      *(int *)(param_1 + 4) = piVar1[1];
      FUN_00803b84(piVar1);
    }
  }
  return;
}

