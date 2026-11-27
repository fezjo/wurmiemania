// 0080dd74 FUN_0080dd74 size=77

void FUN_0080dd74(int param_1,undefined4 param_2,int param_3)

{
  int local_8;
  
  local_8 = param_3;
  FUN_0080db10(*(int *)(param_1 + 0x20),&local_8);
  *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + -1;
  if (*(int *)(param_1 + 0x1c) == 0) {
    *(undefined4 *)(param_1 + 0x24) = 0;
    FUN_0080daa0((int *)(param_1 + 0xc),0xffff);
    FUN_0080dcac(param_1);
    FUN_0080dca0(param_1);
  }
  if (*(int *)(local_8 + 0xc) == 0) {
    FUN_0080db88(*(undefined4 *)(param_1 + 0x20),&local_8);
  }
  return;
}

