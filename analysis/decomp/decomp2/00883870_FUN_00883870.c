// 00883870 FUN_00883870 size=46

void FUN_00883870(int param_1,int param_2)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x30) != 0) {
    iVar1 = FUN_00819390(*(int *)(param_1 + 0x30),param_2);
    if (-1 < iVar1) {
      FUN_008191d4(*(int **)(param_1 + 0x30),iVar1);
      FUN_00821d8c(param_2,param_1);
    }
  }
  return;
}

