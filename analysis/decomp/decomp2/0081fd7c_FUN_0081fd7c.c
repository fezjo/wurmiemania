// 0081fd7c FUN_0081fd7c size=37

void FUN_0081fd7c(int param_1,int *param_2,undefined4 param_3)

{
  *(undefined4 *)(param_1 + 0x28) = param_3;
  *(undefined4 *)(param_1 + 0x20) = param_3;
  *(int **)(param_1 + 0x18) = param_2;
  *(int **)(param_1 + 0x1c) = param_2;
  FUN_00821648(param_1);
  FUN_0081f828(param_1,param_2);
  return;
}

