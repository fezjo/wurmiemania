// 0088c81c FUN_0088c81c size=45

void FUN_0088c81c(int param_1,int param_2)

{
  if (param_2 != *(int *)(param_1 + 0x24)) {
    if (*(int *)(param_1 + 0x24) != 0x7fffffff) {
      glEnd();
    }
    if (param_2 != 0x7fffffff) {
      glBegin();
    }
    *(int *)(param_1 + 0x24) = param_2;
  }
  return;
}

