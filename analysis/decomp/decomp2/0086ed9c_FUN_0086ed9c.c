// 0086ed9c FUN_0086ed9c size=43

void FUN_0086ed9c(int param_1,int param_2,undefined4 param_3,int param_4)

{
  if (param_4 != *(int *)(param_1 + 0x90 + param_2 * 4)) {
    glBindTexture();
    *(int *)(param_1 + 0x90 + param_2 * 4) = param_4;
  }
  return;
}

