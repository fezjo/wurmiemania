// 0088f8e0 FUN_0088f8e0 size=24

void FUN_0088f8e0(int param_1,char param_2)

{
  if (param_2 != *(char *)(param_1 + 0x59)) {
    if (*(char *)(param_1 + 0x59) == '\0') {
      FUN_0088f8f8(param_1);
    }
    else {
      FUN_0088fb30(param_1);
    }
  }
  return;
}

