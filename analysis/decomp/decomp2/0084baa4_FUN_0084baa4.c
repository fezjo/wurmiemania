// 0084baa4 FUN_0084baa4 size=14

undefined4 FUN_0084baa4(int param_1)

{
  if (*(int *)(param_1 + 0x5c) == 0) {
    return 0;
  }
  return *(undefined4 *)(*(int *)(param_1 + 0x5c) + 8);
}

