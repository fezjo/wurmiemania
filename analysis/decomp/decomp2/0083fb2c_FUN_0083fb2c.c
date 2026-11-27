// 0083fb2c FUN_0083fb2c size=33

void FUN_0083fb2c(int *param_1,int param_2)

{
  if (((*(byte *)(param_1 + 7) & 0x10) == 0) || (param_1[0xc] == 0)) {
    (**(code **)(*param_1 + -0x10))();
    return;
  }
  *(undefined4 *)(param_2 + 0xc) = 1;
  return;
}

