// 00809504 FUN_00809504 size=20

int * FUN_00809504(int param_1)

{
  int *piVar1;
  
  piVar1 = (int *)FUN_0080273c(param_1 + 4);
  *piVar1 = param_1 + 4;
  return piVar1 + 1;
}

