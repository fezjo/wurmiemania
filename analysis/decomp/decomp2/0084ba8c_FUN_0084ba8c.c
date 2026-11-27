// 0084ba8c FUN_0084ba8c size=14

undefined4 FUN_0084ba8c(int param_1)

{
  if (*(int *)(param_1 + 0x44) == 0) {
    return 0;
  }
  return *(undefined4 *)(*(int *)(param_1 + 0x44) + 0x10);
}

