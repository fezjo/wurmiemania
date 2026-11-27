// 0083b2f8 FUN_0083b2f8 size=34

void FUN_0083b2f8(int param_1,int *param_2)

{
  *(int *)(param_1 + 0x40) = *param_2;
  *(int *)(param_1 + 0x44) = param_2[1];
  *(int *)(param_1 + 0x48) = param_2[2] - *param_2;
  *(int *)(param_1 + 0x4c) = param_2[3] - param_2[1];
  FUN_00839710(param_1);
  return;
}

