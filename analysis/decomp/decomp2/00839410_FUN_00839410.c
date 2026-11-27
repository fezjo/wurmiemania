// 00839410 FUN_00839410 size=31

void FUN_00839410(int param_1,char param_2)

{
  if (param_2 != *(char *)(param_1 + 0x61)) {
    *(char *)(param_1 + 0x61) = param_2;
    FUN_00839710(param_1);
  }
  return;
}

