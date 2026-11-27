// 00839a5c FUN_00839a5c size=30

void FUN_00839a5c(int param_1,undefined4 *param_2)

{
  *param_2 = *(undefined4 *)(param_1 + 0x40);
  param_2[1] = *(undefined4 *)(param_1 + 0x44);
  param_2[2] = *(int *)(param_1 + 0x40) + *(int *)(param_1 + 0x48);
  param_2[3] = *(int *)(param_1 + 0x44) + *(int *)(param_1 + 0x4c);
  return;
}

