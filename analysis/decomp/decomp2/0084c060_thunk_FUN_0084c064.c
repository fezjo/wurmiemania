// 0084c060 thunk_FUN_0084c064 size=2

undefined4 thunk_FUN_0084c064(int param_1)

{
  while (*(int *)(param_1 + 100) != 0) {
    param_1 = *(int *)(param_1 + 100);
  }
  return *(undefined4 *)(param_1 + 0x70);
}

