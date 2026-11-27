// 00892bd0 FUN_00892bd0 size=39

void FUN_00892bd0(int param_1,int param_2,undefined4 param_3)

{
  undefined4 extraout_ECX;
  
  if (*(int *)(param_1 + 0x38) != 0) {
    FUN_00821d8c(*(int *)(param_1 + 0x38),param_1);
    param_3 = extraout_ECX;
  }
  *(int *)(param_1 + 0x38) = param_2;
  if (param_2 != 0) {
    FUN_00821b5c(param_2,param_1,param_3);
  }
  return;
}

