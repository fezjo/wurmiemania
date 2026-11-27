// 0083f324 FUN_0083f324 size=17

undefined4 FUN_0083f324(int param_1)

{
  if (*(int *)(param_1 + 0x178) == 0) {
    return 0;
  }
  return *(undefined4 *)(*(int *)(param_1 + 0x178) + 8);
}

