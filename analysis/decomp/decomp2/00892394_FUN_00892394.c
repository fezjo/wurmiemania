// 00892394 FUN_00892394 size=45

void FUN_00892394(int param_1,undefined4 param_2,undefined4 param_3,float param_4)

{
  float10 in_ST0;
  
  if (param_4 != *(float *)(param_1 + 0x24)) {
    FUN_008618b0();
    *(float *)(param_1 + 0x24) = (float)in_ST0;
    *(byte *)(param_1 + 0x3e) = *(byte *)(param_1 + 0x3e) | 4;
  }
  return;
}

