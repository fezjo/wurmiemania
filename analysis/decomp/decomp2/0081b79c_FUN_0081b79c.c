// 0081b79c FUN_0081b79c size=31

void FUN_0081b79c(int *param_1,char param_2)

{
  if (param_2 != (char)param_1[7]) {
    if (param_2 != '\0') {
      (**(code **)(*param_1 + 0x90))();
    }
    *(char *)(param_1 + 7) = param_2;
  }
  return;
}

