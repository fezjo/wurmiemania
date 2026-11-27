// 0084d634 FUN_0084d634 size=58

void FUN_0084d634(int param_1,int param_2)

{
  undefined4 extraout_ECX;
  
  if (*(int *)(param_1 + 0x48) != 0) {
    FUN_00847864(*(int *)(param_1 + 0x48),*(int *)(param_1 + 0x44));
  }
  *(int *)(param_1 + 0x48) = param_2;
  if (param_2 != 0) {
    FUN_008478a8(param_2,*(int *)(param_1 + 0x44));
    FUN_00821b5c(*(int *)(param_1 + 0x48),param_1,extraout_ECX);
  }
  FUN_0084ce48(param_1);
  return;
}

