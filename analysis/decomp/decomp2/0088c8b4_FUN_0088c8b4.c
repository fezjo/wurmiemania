// 0088c8b4 FUN_0088c8b4 size=61

void FUN_0088c8b4(int param_1,int param_2)

{
  if ((0 < param_2) && (param_2 != *(int *)(param_1 + 0x38))) {
    *(int *)(param_1 + 0x38) = param_2;
    FUN_0088c84c(param_1);
    glLineWidth();
    glPointSize();
  }
  return;
}

