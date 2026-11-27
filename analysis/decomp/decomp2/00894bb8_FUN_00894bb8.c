// 00894bb8 FUN_00894bb8 size=60

void FUN_00894bb8(int param_1,int param_2)

{
  int *piVar1;
  int *piVar2;
  int *unaff_EBX;
  
  if (*(int **)(param_1 + 4) != (int *)0x0) {
    piVar2 = *(int **)(param_1 + 4);
    if (param_2 == 0) {
      FUN_00894b88(param_1);
    }
    else {
      for (; piVar1 = piVar2, param_2 != 0; param_2 = param_2 + -1) {
        piVar2 = (int *)piVar1[1];
        unaff_EBX = piVar1;
      }
      if (piVar1 != (int *)0x0) {
        if (piVar1 == *(int **)(param_1 + 8)) {
          *(int **)(param_1 + 8) = unaff_EBX;
        }
        unaff_EBX[1] = piVar1[1];
        FUN_00803b84(piVar1);
      }
    }
  }
  return;
}

