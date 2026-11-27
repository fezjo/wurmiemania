// 00851894 FUN_00851894 size=58

void FUN_00851894(int param_1,char param_2)

{
  if (param_2 != *(char *)(param_1 + 0x210)) {
    *(char *)(param_1 + 0x210) = param_2;
    if (param_2 == '\0') {
      FUN_008513c8(*(int *)(param_1 + 0x208),0);
      FUN_008513c8(*(int *)(param_1 + 0x20c),0);
    }
    else {
      FUN_00851870(param_1);
    }
  }
  return;
}

