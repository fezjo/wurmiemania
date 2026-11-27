// 0084c3cc FUN_0084c3cc size=58

void FUN_0084c3cc(int param_1,int param_2)

{
  undefined4 extraout_ECX;
  
  if (*(int *)(param_1 + 0x7c) != 0) {
    FUN_00847864(*(int *)(param_1 + 0x7c),*(int *)(param_1 + 0x78));
  }
  *(int *)(param_1 + 0x7c) = param_2;
  if (param_2 != 0) {
    FUN_008478a8(param_2,*(int *)(param_1 + 0x78));
    FUN_00821b5c(*(int *)(param_1 + 0x7c),param_1,extraout_ECX);
  }
  FUN_0084c43c(param_1);
  return;
}

