// 0087d104 FUN_0087d104 size=14

undefined4 FUN_0087d104(int param_1)

{
  if (*(int *)(param_1 + 0x60) == 0) {
    return 0;
  }
  return *(undefined4 *)(*(int *)(param_1 + 0x60) + 0xc);
}

