// 0086773c FUN_0086773c size=73

void FUN_0086773c(int param_1,float *param_2,float *param_3,float *param_4,float param_5)

{
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  float10 in_ST0;
  float10 in_ST1;
  float10 in_ST2;
  
  FUN_00867610(*(int *)(param_1 + 4),*(int *)(param_1 + 0x14),param_3,param_5);
  *param_2 = (float)in_ST0;
  FUN_00867610(*(int *)(param_1 + 8),*(int *)(param_1 + 0x14),extraout_ECX,param_5);
  *param_3 = (float)in_ST1;
  FUN_00867610(*(int *)(param_1 + 0xc),*(int *)(param_1 + 0x14),extraout_ECX_00,param_5);
  *param_4 = (float)in_ST2;
  return;
}

