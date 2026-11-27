// 00877770 FUN_00877770 size=16

void FUN_00877770(int *param_1,char param_2)

{
  if (param_2 != (char)param_1[8]) {
    *(char *)(param_1 + 8) = param_2;
    (**(code **)(*param_1 + 0x10))(param_1,param_1);
  }
  return;
}

