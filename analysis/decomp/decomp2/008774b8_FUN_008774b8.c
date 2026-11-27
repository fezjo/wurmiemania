// 008774b8 FUN_008774b8 size=17

void FUN_008774b8(int param_1)

{
  if (*(int **)(param_1 + 0x18) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x18) + 0x10))();
  }
  return;
}

