// 0083c0dc FUN_0083c0dc size=32

undefined4 FUN_0083c0dc(int param_1)

{
  if (*(int **)(param_1 + 0x6c) != (int *)0x0) {
    param_1 = (**(code **)(**(int **)(param_1 + 0x6c) + 0x38))();
    if ((char)param_1 != '\0') {
      return 0;
    }
  }
  return CONCAT31((int3)((uint)param_1 >> 8),1);
}

