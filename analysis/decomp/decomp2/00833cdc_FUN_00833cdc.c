// 00833cdc FUN_00833cdc size=34

void FUN_00833cdc(int *param_1,int *param_2)

{
  FUN_0083d714(param_1,param_2);
  if (*(char *)((int)param_1 + 0x209) != '\0') {
    param_2[1] = param_2[1] | 0x2000;
  }
  return;
}

