// 0089236c FUN_0089236c size=40

void FUN_0089236c(int param_1,undefined4 param_2,undefined4 param_3,float param_4)

{
  float10 in_ST0;
  
  if (param_4 != *(float *)(param_1 + 0x20)) {
    FUN_008618dc();
    *(float *)(param_1 + 0x20) = (float)in_ST0;
    *(byte *)(param_1 + 0x3e) = *(byte *)(param_1 + 0x3e) | 4;
  }
  return;
}

