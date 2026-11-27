// 0083446c FUN_0083446c size=37

void FUN_0083446c(int param_1)

{
  FUN_0083479c(param_1);
  if (*(int *)(param_1 + 0x1c) != 0) {
    (**(code **)(**(int **)(param_1 + 0x1c) + 0x14))
              (*(int **)(param_1 + 0x1c),*(undefined4 *)(param_1 + 0xc));
    FUN_008062d4((int *)(param_1 + 0x1c));
  }
  return;
}

