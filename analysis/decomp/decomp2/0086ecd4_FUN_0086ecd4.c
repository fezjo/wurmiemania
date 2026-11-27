// 0086ecd4 FUN_0086ecd4 size=61

void FUN_0086ecd4(int param_1,int param_2,undefined4 param_3,float param_4)

{
  if (*(float *)(param_1 + 0x30 + (param_2 + -0x404) * 0x40) != param_4) {
    *(float *)(param_1 + 0x30 + (param_2 + -0x404) * 0x40) = param_4;
    glMaterialfv();
  }
  return;
}

