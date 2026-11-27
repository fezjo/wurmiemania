// 008046c0 FUN_008046c0 size=37

void FUN_008046c0(int *param_1)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = *param_1;
  piVar1 = param_1 + 1;
  do {
    FUN_00806798(*(undefined4 **)piVar1[1],(int *)*piVar1);
    piVar1 = piVar1 + 2;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  return;
}

