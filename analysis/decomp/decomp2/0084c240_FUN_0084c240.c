// 0084c240 FUN_0084c240 size=32

undefined4 FUN_0084c240(int param_1)

{
  if (*(int **)(param_1 + 0x44) != (int *)0x0) {
    param_1 = (**(code **)(**(int **)(param_1 + 0x44) + 0x38))();
    if ((char)param_1 != '\0') {
      return 0;
    }
  }
  return CONCAT31((int3)((uint)param_1 >> 8),1);
}

