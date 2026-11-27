// 00801478 FUN_00801478 size=24

void FUN_00801478(int *param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)param_1[1];
  iVar2 = *param_1;
  *piVar1 = iVar2;
  *(int **)(iVar2 + 4) = piVar1;
  *param_1 = (int)DAT_008c55e4;
  DAT_008c55e4 = param_1;
  return;
}

