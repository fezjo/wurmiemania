// 00819d1c FUN_00819d1c size=33

void FUN_00819d1c(int param_1,char param_2)

{
  int *piVar1;
  
  piVar1 = *(int **)(param_1 + 4);
  if ((piVar1 != (int *)0x0) && (piVar1[3] == 0)) {
    if (param_2 != '\0') {
      param_1 = 0;
    }
    (**(code **)(*piVar1 + 0x1c))(piVar1,param_1);
  }
  return;
}

