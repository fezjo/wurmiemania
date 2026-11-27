// 008706c8 FUN_008706c8 size=164

int FUN_008706c8(undefined4 *param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  float local_14 [3];
  int local_8;
  
  local_8 = param_3;
  FUN_0086ab10((int *)param_1[5],param_2,param_3,param_4);
  if (*(char *)(param_1 + 1) != '\0') {
    FUN_00861530((float *)(*(int *)(param_1[8] + 0x24) + param_2 * 0xc),
                 (float *)(*(int *)(param_1[8] + 0x24) + local_8 * 0xc),
                 (float *)(*(int *)(param_1[8] + 0x24) + param_4 * 0xc),local_14);
    FUN_0086a600((int *)param_1[6],local_14);
  }
  iVar1 = FUN_0086acd0((int *)param_1[4],0);
  FUN_00870630(param_1,param_2,local_8,iVar1);
  FUN_00870630(param_1,local_8,param_4,iVar1);
  FUN_00870630(param_1,param_4,param_2,iVar1);
  return iVar1;
}

