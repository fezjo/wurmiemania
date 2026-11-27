// 0085856c FUN_0085856c size=96

void FUN_0085856c(int param_1,int param_2)

{
  if (param_2 == *(int *)(param_1 + 0x44)) {
    *(undefined4 *)(param_1 + 0x44) = 0;
  }
  if (param_2 == *(int *)(param_1 + 0x48)) {
    *(undefined4 *)(param_1 + 0x48) = 0;
  }
  if (param_2 == *(int *)(DAT_008c5be0 + 100)) {
    *(undefined4 *)(DAT_008c5be0 + 100) = 0;
  }
  if (param_2 == *(int *)(DAT_008c5be0 + 0x68)) {
    *(undefined4 *)(DAT_008c5be0 + 0x68) = 0;
    *(undefined4 *)(DAT_008c5be0 + 0x6c) = 0;
  }
  if (param_2 == *(int *)(DAT_008c5be0 + 0x78)) {
    *(undefined4 *)(DAT_008c5be0 + 0x78) = 0;
  }
  if (param_2 == *(int *)(param_1 + 0x60)) {
    *(undefined4 *)(param_1 + 0x60) = 0;
  }
  FUN_008572a0(DAT_008c5be0);
  return;
}

